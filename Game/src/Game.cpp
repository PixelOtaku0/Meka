#include <Game.hpp>
#include <Components.hpp>
#include <model.hpp>


constexpr i32 FPS_logCnt = 32;
static f32 FPS = 60.0f;
static i32 FPS_logSize = 0;
static f32 FPSs[FPS_logCnt] = { 0.0f };

static f32 Y = 0.0f;


namespace MK {

	void GameLayer::OnAttach() {

		// initialize stuff
		scene = MakeRef<Scene>();
		camController.init();

		// Get Handles
		font0 = AssetManager::getHandle("font0");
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
		if (Input::IsKeyJustPressed(KEY_TAB)) {
			TabOpen = !TabOpen;
		}

		if (Input::IsKeyPressed(KEY_P)) {
			Y += 1.0f;
		}
		if (Input::IsKeyPressed(KEY_L)) {
			Y -= 1.0f;
		}

		// Clear screen.
		glClearColor(0.2f, 0.3f, 0.35f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

		// Draw terrain.
		terrain.draw(camController.getPos(), camController.getProj() * camController.getView());

		// Draw model.
		renderer.begin(camController.getProj(), camController.getView());

		renderer.submit(model0, {0.0f, Y, 0.0f});

		renderer.end();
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
			ss << "Y offset: " << Y << "\n";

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