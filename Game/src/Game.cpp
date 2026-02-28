#include <Game.hpp>
#include <Components.hpp>
#include <Chunk.hpp>

// TODO: add a bunch of this to their own classes before this becomes spagetti. But as of right now it works just fine.
static MK::BlockType selectedBlock = MK::BlockType::DIRT;

static bool TabOpen = false;

static f32 FPS = 60.0f;

constexpr i32 FPS_logCnt = 32;
static i32 FPS_logSize = 0;
static f32 FPSs[FPS_logCnt] = { 0.0f };


namespace MK {

	void GameLayer::OnAttach() {

		// initialize stuff
		scene = MakeRef<Scene>();
		terrain.init();
		camController.init();

	}
	void GameLayer::OnDetach() {
		// ...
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

				/*
				std::cout << "Voxel Ray Traversal Summary:\n";
				std::cout << "Distance to Voxel: " << ht.distance << std::endl;
				std::cout << "Block Position   : [" << ht.blockPos.x << ", " << ht.blockPos.y << ", " << ht.blockPos.z << "]\n";
				std::cout << "Face Normal      : [" << ht.hitNormal.x << ", " << ht.hitNormal.y << ", " << ht.hitNormal.z << "]\n";
				std::cout << "Hit Point        : [" << ht.hitPoint.x << ", " << ht.hitPoint.y << ", " << ht.hitPoint.z << "]\n\n";
				*/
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

	}

	void GameLayer::OnUIRender(UI::UIContext& ui) {

		// Debugging Tab.
		if (TabOpen) {
			ui.overlay({ 16.0f, 16.0f, 320.0f, 680.0f }, { 0.3f, 0.2f, 0.1f, 0.5f });

				// Panel name and stuff
				ui.text("font0", "Debug", {4.0f, 4.0f});

				// Frame Rate
				ui.text("font0", "Current FPS: " + std::to_string((i32)FPS), {4.0f, 22.0f});

				// Player position
				ivec3 pos = ivec3(camController.getPos());
				ui.text("font0", "Player Pos: [" + std::to_string(pos.x) + ", " + std::to_string(pos.y) + ", " + std::to_string(pos.z) + "]", { 4.0f, 40.0f });

			ui.end();
		}

		if (camController.ShiftLock()) {

			f32 l = 24.0f;							// length
			f32 w = 4.0f;							// width / thickness
			vec2 c = vec2(Window::getSize() / 2);	// center

			// Draw Cross-hair.
			ui.quad({ c.x - (l / 2), c.y - (w / 2), l, w}, { 0.8f, 0.8f, 0.8f, 1.0f });
			ui.quad({ c.x - (w / 2), c.y - (l / 2), w, l }, { 0.8f, 0.8f, 0.8f, 1.0f });

		}

	}

} // MK