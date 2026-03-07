#include <Game.hpp>
#include <Components.hpp>
#include <model.hpp>

// TODO: add a bunch of this to their own classes before this becomes spagetti. But as of right now it works just fine.
static MK::BlockType selectedBlock = MK::BlockType::DIRT;

static bool TabOpen = false;

static f32 FPS = 60.0f;

constexpr i32 FPS_logCnt = 32;
static i32 FPS_logSize = 0;
static f32 FPSs[FPS_logCnt] = { 0.0f };

MK::Model* model = nullptr;
MK::Shader* shader = nullptr;


namespace MK {

	void GameLayer::OnAttach() {

		// initialize stuff
		scene = MakeRef<Scene>();
		terrain.init();
		camController.init();

		model = new Model();
		model->loadModelData("assets/models/ball.glb");

		shader = new Shader();
		shader->create_from_src(
			R"(
				#version 430 core

				layout (location = 0) in vec3 aPos;
				layout (location = 1) in vec3 aNorm;

				uniform mat4 u_mvp;

				void main() {
					gl_Position = u_mvp * vec4(aPos, 1.0);
				}
			)",
			R"(
				#version 430 core

				layout (location = 0) out vec4 fragCol;

				void main() {
					fragCol = vec4(0.3, 0.0, 0.2, 1.0);
				}
			)"
		);

	}
	void GameLayer::OnDetach() {
		model->deleteModelData();
		delete model;
		model = nullptr;

		delete shader;
		shader = nullptr;
	}
	void GameLayer::OnUpdate(f32 dt) {

		for (i32 i = FPS_logCnt - 1; i >= 0; i--) {
			FPSs[i + 1] = FPSs[i];
		}
		FPS_logSize = std::clamp(FPS_logSize + 1, 0, FPS_logCnt);
		FPSs[0] = (dt == 0.0f) ? 60.0f : 1.0 / dt;

		// Update FPS
		FPS = 0.0;
		for (i32 i = 0; i < FPS_logSize; i++) FPS += FPSs[i];
		FPS /= FPS_logSize;

		// Update camera controller
		camController.OnUpdate(scene, dt);
		terrain.update(camController.getPos());

		// DDA testing
		if (Input::IsKeyPressed(KEY_J)) {
			vec3 p = camController.getPos();
			terrain.add(p.x, p.y, p.z, selectedBlock);
		}
		if (Input::IsKeyPressed(KEY_O)) {
			auto ht = terrain.traverseGrid(camController.getPos(), camController.getForward(), 16);
			if (ht.hit) {
				ivec3 bp = ht.blockPos + ht.hitNormal;
				terrain.add(bp.x, bp.y, bp.z, selectedBlock);
			}
		}
		if (Input::IsKeyJustPressed(KEY_0)) {
			selectedBlock = BlockType::AIR;
		}
		if (Input::IsKeyJustPressed(KEY_1)) {
			selectedBlock = BlockType::DIRT;
		}
		if (Input::IsKeyJustPressed(KEY_2)) {
			selectedBlock = BlockType::GRASS;
		}
		if (Input::IsKeyJustPressed(KEY_TAB)) TabOpen = !TabOpen;

		// Clear screen.
		glClearColor(0.2f, 0.3f, 0.35f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

		// Draw Models.
		shader->bind();
		shader->SetMat4("u_mvp", camController.getProj() * camController.getView() * mat4(1.0f));

		for (auto& mesh : model->meshes) {

			mesh.vao.bind();
			mesh.vbo.bind();
			mesh.ibo.bind();

			glDrawElements(GL_TRIANGLES, mesh.indices.size(), GL_UNSIGNED_INT, (const void*)0);

			mesh.vao.unbind();
		}

		// Draw terrain.
		terrain.draw(camController.getPos(), camController.getProj() * camController.getView());

	}

	void GameLayer::OnUIRender(UI::UIContext& ui) {

		UI::Widget::Style s = {};
		s.color = { 0.1f, 0.3f, 0.5f, 0.5f };
		s.rounding = 6.0f;

		// Debugging Tab.
		if (TabOpen) {
			ui.overlay({ 16.0f, 16.0f, 320.0f, 680.0f }, s);

				ivec3 pos = ivec3(camController.getPos());

				std::stringstream ss;
				ss << "Debug\n";
				ss << "Current FPS: " << (f32)FPS << "\n";
				ss << "Player Pos: (" << pos.x << ", " << pos.y << ", " << pos.z << ")\n";
				ss << "Chunk Count: " << terrain.getChunkCnt() << "\n";

				// Draw text
				ui.text("font0", ss.str(), {4.0f, 4.0f});

			ui.end();
		}

		if (camController.ShiftLock()) {

			f32 l = 24.0f;							// length
			f32 w = 4.0f;							// width / thickness
			vec2 c = vec2(Window::getSize() / 2);	// center

			// Draw Cross-hair.
			s.color = vec4(1.0f);
			ui.quad({ c.x - (l / 2), c.y - (w / 2), l, w}, s);
			ui.quad({ c.x - (w / 2), c.y - (l / 2), w, l }, s);

		}

	}

} // MK