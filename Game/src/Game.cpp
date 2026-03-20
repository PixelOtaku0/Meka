#include <Game.hpp>
#include <Components.hpp>
#include <model.hpp>


constexpr i32 FPS_logCnt = 32;
static f32 FPS = 60.0f;
static i32 FPS_logSize = 0;
static f32 FPSs[FPS_logCnt] = { 0.0f };


namespace MK {

	void GameLayer::OnAttach() {

		// initialize stuff
		scene = MakeRef<Scene>();
		terrain.init();
		camController.init();

		// Get Handles
		font0 = AssetManager::getHandle("font0");
		shader0 = AssetManager::getHandle("shader0");
		model0 = AssetManager::getHandle("model0");
	}
	void GameLayer::OnDetach() {

	}
	void GameLayer::OnUpdate(f32 dt) {

		// Update FPS counter
		for (i32 i = FPS_logCnt - 1; i >= 0; i--) {
			FPSs[i + 1] = FPSs[i];
		}
		FPS_logSize = std::clamp(FPS_logSize + 1, 0, FPS_logCnt);
		FPSs[0] = (dt == 0.0f) ? 60.0f : 1.0 / dt;

		FPS = 0.0;
		for (i32 i = 0; i < FPS_logSize; i++) FPS += FPSs[i];
		FPS /= FPS_logSize;

		// Update camera controller
		camController.OnUpdate(scene, dt);
		terrain.update(camController.getPos());

		// DDA testing
		if (Input::IsKeyJustPressed(KEY_J)) {
			std::cout << "Adding block:\n    type: ";

			switch (selectedBlock) {
			case BlockType::AIR:
				std::cout << "\033[1;36m'AIR'\033[0m\n";
				break;
			case BlockType::DIRT:
				std::cout << "\033[1;36m'AIR'\033[0m\n";
				break;
			case BlockType::GRASS:
				std::cout << "\033[1;36m'AIR'\033[0m\n";
				break;
			default:
				std::cout << "\033[31mINVALID BLOCK TYPE\033[0m :" << static_cast<i32>(selectedBlock) << std::endl;
				break;
			}

			vec3 p = camController.getPos();
			terrain.add(p.x, p.y, p.z, BlockType::GRASS);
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

		// Draw terrain.
		terrain.draw(camController.getPos(), camController.getProj() * camController.getView());

		Ref<Shader> _shader0 = AssetManager::getShader(AssetManager::getHandle("shader0"));
		if (_shader0) {
			_shader0->bind();
			_shader0->SetMat4("MV", camController.getProj() * camController.getView());
		}
		else std::cout << "failed to get the shader!!!\n";

		Ref<Model> _model0 = AssetManager::getModel(model0);
		if (_model0) {
			for (auto& mesh : _model0->meshes) {
				mesh.vao.bind();
				mesh.vbo.bind();
				mesh.ibo.bind();
				glDrawElements(GL_TRIANGLES, mesh.indices.size(), GL_UNSIGNED_INT, (const void*)0);
				mesh.vao.unbind();
			}
		}
		else std::cout << "failed to get the model!!!\n";

	}

	void GameLayer::OnUIRender(UI::UIContext& ui) {


		UI::Widget::Style s = {};
		s.color = { 0.4f, 0.3f, 0.2f, 0.5f };
		s.rounding = 12.0f;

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
			ui.text(font0, ss.str(), { 4.0f, 4.0f });

			ui.end();
		}

		if (camController.ShiftLock()) {

			f32 l = 24.0f;							// length
			f32 w = 4.0f;							// width / thickness
			vec2 c = vec2(Window::getSize() / 2);	// center

			// Draw Cross-hair.
			s.color = vec4(1.0f);
			ui.quad({ c.x - (l / 2), c.y - (w / 2), l, w }, {});
			ui.quad({ c.x - (w / 2), c.y - (l / 2), w, l }, {});

		}

	}

} // MK