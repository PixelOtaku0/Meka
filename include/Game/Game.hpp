#pragma once

#include <config.hpp>
#include <layer.hpp>
#include <scene.hpp>
#include <objects.hpp>
#include <shader.hpp>
#include <camera.hpp>

namespace MK {

	class GameLayer: public Layer {
	public:
		GameLayer() = default;

		virtual void OnAttach() override;
		virtual void OnDetach() override;
		virtual void OnUpdate(f32 dt) override;

	private:
		Scene scn;

		VertexArray m_vao;
		VertexBuffer m_vbo;
		IndexBuffer m_ibo;

		Shader m_shader;

		Cam m_camera;
	};

} // MK