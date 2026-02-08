#pragma once

#include <config.hpp>
#include <layer.hpp>
#include <scene.hpp>
#include <objects.hpp>
#include <shader.hpp>
#include <camera.hpp>

#include <Game/Chunk.hpp>
#include <Game/CameraController.hpp>

namespace MK {

	class GameLayer: public Layer {
	public:
		GameLayer() = default;

		virtual void OnAttach() override;
		virtual void OnDetach() override;
		virtual void OnUpdate(f32 dt) override;

	private:
		Ref<Scene> scene;
		CamController camController;
		Terrain terrain;

		// cross-hair stuff
		VertexArray vao;
		VertexBuffer vbo;
		IndexBuffer ibo;
	};

} // MK