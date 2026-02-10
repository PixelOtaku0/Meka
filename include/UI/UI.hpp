#pragma once

#include <config.hpp>
#include <layer.hpp>
#include <shader.hpp>
#include <objects.hpp>

namespace MK {

	class UILayer : public Layer {
	public:
		UILayer() = default;

		virtual void OnAttach() override;
		virtual void OnDetach() override;
		virtual void OnUpdate(f32 dt) override;

	private:

		VertexArray m_vao;
		VertexBuffer m_vbo;
		IndexBuffer m_ibo;
		Shader m_shader;
	};

} // MK