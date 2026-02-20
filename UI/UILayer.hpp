#pragma once

#include <Meka/Meka.hpp>

namespace MK {

	class UILayer : public MK::Layer {
	public:
		UILayer() = default;

		virtual void OnAttach() override;
		virtual void OnDetach() override;
		virtual void OnUpdate(f32 dt) override;
		virtual void OnUIRender(UI::UIContext& ui) override;

	private:

		Shader m_shader;

		VertexArray m_vao;
		VertexBuffer m_vbo;
		IndexBuffer m_ibo;

		UI::Font m_font;
		UI::UIRenderer m_renderer;
	};

} // ui