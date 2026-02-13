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


namespace MK {

	void GameLayer::OnAttach() {

		// initialize stuff
		scene = MakeRef<Scene>();
		terrain.init();
		camController.init();

		// init the UI stuff
		f32 vertices[] = {
			-0.01f, -0.01f,
			 0.01f, -0.01f,
			 0.01f,  0.01f,
			-0.01f,  0.01f,
		};
		u32 indices[] = {
			0, 1, 2,
			2, 3, 0
		};

		m_vao.bind();

		m_vbo.bind();
		m_vbo.setData(vertices, sizeof(vertices));
		m_vbo.setLayout({
			AttribType::FLOAT2
			});

		m_ibo.bind();
		m_ibo.setData(indices, sizeof(indices));

		m_vao.unbind();

		// Enable stuff
		glEnable(GL_CULL_FACE);
		glCullFace(GL_BACK);
		glFrontFace(GL_CCW);

		// glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);

	}
	void GameLayer::OnDetach() {
		m_ibo.del();
		m_vbo.del();
		m_vao.del();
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
		glEnable(GL_DEPTH_TEST);
		glClearColor(0.2f, 0.3f, 0.35f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

		// Draw terrain.
		terrain.draw(camController.getPos(), camController.getProj() * camController.getView());

		// draw UI stuff
		AssetManager::getShader("UI")->bind();

		m_vao.bind();
		m_ibo.bind();
		glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, (void*)0);
		m_vao.unbind();
	}

} // MK