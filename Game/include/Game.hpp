#pragma once

#include <Meka/Meka.hpp>
#include <Chunk.hpp>
#include <CameraController.hpp>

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

		VertexArray m_vao;
		VertexBuffer m_vbo;
		IndexBuffer m_ibo;
	};

} // MK