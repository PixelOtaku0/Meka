#include <Game.hpp>
#include <Components.hpp>
#include <Chunk.hpp>

// TODO: add a bunch of this to their own classes before this becomes spagetti. But as of right now it works just fine.
static MK::BlockType selectedBlock = MK::BlockType::DIRT;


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

		// Clear screen.
		glClearColor(0.2f, 0.3f, 0.35f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

		// Draw terrain.
		terrain.draw(camController.getPos(), camController.getProj() * camController.getView());

	}

	void GameLayer::OnUIRender(UI::UIContext& ui) {

		ivec3 pos = ivec3(camController.getPos());
		ui.text("font0", "Player Pos: [" + std::to_string(pos.x) + ", " + std::to_string(pos.y) +", " + std::to_string(pos.z) +"]", {8.0f, 24.0f}, {0.3f, 0.8f, 0.4f, 1.0f});

		if (camController.ShiftLock()) {

			f32 l = 24.0f;							// length
			f32 w = 4.0f;							// width / thickness
			vec2 c = vec2(Window::getSize() / 2);	// center

			// Draw Cross-hair.
			ui.quad({ c.x - (l / 2), c.y - (w / 2), l, w}, { 0.8f, 0.8f, 0.8f, 1.0f });
			ui.quad({ c.x - (w / 2), c.y - (l / 2), w, l }, { 0.8f, 0.8f, 0.8f, 1.0f });

			ui.quad({ 32.0f, 32.0f, 256.0f, 256.0f }, { 0.8f, 0.6f, 0.5f, 0.3f });

		}

	}

} // MK