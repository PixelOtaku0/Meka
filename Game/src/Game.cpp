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

		// glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
	}
	void GameLayer::OnDetach() {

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

				std::cout << "Voxel Ray Traversal Summary:\n";
				std::cout << "Distance to Voxel: " << ht.distance << std::endl;
				std::cout << "Block Position   : [" << ht.blockPos.x << ", " << ht.blockPos.y << ", " << ht.blockPos.z << "]\n";
				std::cout << "Face Normal      : [" << ht.hitNormal.x << ", " << ht.hitNormal.y << ", " << ht.hitNormal.z << "]\n";
				std::cout << "Hit Point        : [" << ht.hitPoint.x << ", " << ht.hitPoint.y << ", " << ht.hitPoint.z << "]\n\n";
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
		// Enable stuff
		glEnable(GL_CULL_FACE);
		glCullFace(GL_BACK);
		glFrontFace(GL_CCW);
		glEnable(GL_DEPTH_TEST);
		glClearColor(0.2f, 0.3f, 0.35f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

		// Draw terrain.
		terrain.draw(camController.getPos(), camController.getProj() * camController.getView());

	}

	void GameLayer::OnUIRender(UI::UIContext& ui) {


		if (camController.ShiftLock()) {

			f32 l = 20.0f;							// length
			f32 w = 2.0f;							// width / thickness
			vec2 c = vec2(Window::getSize() / 2);	// center

			// Draw Cross-hair.
			ui.overlay({ c.x - (l / 2), c.y - (w / 2), l, w}, { 0.5f, 0.5f, 0.5f });
			ui.end();
			ui.overlay({ c.x - (w / 2), c.y - (l / 2), w, l }, { 0.5f, 0.5f, 0.5f });
			ui.end();

		}

	}

} // MK