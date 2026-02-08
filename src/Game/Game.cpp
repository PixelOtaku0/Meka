#include <Game/Game.hpp>
#include <iostream>

#include <application.hpp>
#include <window.hpp>
#include <input.hpp>
#include <scene.hpp>
#include <glad/glad.h>

#include <Game/Components.hpp>
#include <Game/Chunk.hpp>

// TODO: add a bunch of this to their own classes before this becomes spagetti. But as of right now it works just fine.
static MK::BlockType selectedBlock = MK::BlockType::DIRT;

static i32 frame = 0;


namespace MK {

	void GameLayer::OnAttach() {

		scene = MakeRef<Scene>();
		terrain.init();
		camController.init();

		// Enable stuff
		glEnable(GL_DEPTH_TEST);
		glEnable(GL_CULL_FACE);
		glCullFace(GL_BACK);
		glFrontFace(GL_CCW);

		// glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);

	}
	void GameLayer::OnDetach() {
		// ...
	}
	void GameLayer::OnUpdate(f32 dt) {
		
		// Update camera controller
		camController.OnUpdate(scene, dt);
		terrain.update(camController.getPos());

		// DDA testing
		if (Input::IsKeyJustPressed(KEY_L)) {
			f32 d = terrain.traverseGrid(camController.getPos(), camController.getForward(), 128);
			std::cout << "distance to nearest voxel: " << d << std::endl << std::endl;
		}

		if (Input::IsKeyPressed(KEY_J)) {
			vec3 p = camController.getPos();
			terrain.add(p.x, p.y, p.z, selectedBlock);
		}
		if (Input::IsKeyJustPressed(KEY_P)) {
			vec3 p = camController.getPos();
			std::cout << "CamPos = [" << p.x << "," << p.y << "," << p.z << "]\n";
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
		if (Input::IsKeyJustPressed(KEY_O)) {
			vec3 p = camController.getPos();
			std::cout << "current block is of type: " << (i32)terrain.getBlock(p.x, p.y, p.z) << std::endl;
		}

		// Clear screen.
		glClearColor(0.15f, 0.10f, 0.20f, 1.00f);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

		// Draw terrain.
		terrain.draw(camController.getPos(), camController.getProj() * camController.getView());
	}

} // MK