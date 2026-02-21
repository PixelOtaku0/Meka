#pragma once

#include "../config.hpp"
#include "../objects.hpp"
#include "../shader.hpp"
#include "ui_widgets.hpp"
#include "ui_builder.hpp"

namespace MK::UI {

	constexpr i32 texCnt = 16;

	class UIRenderer {
	public:
		UIRenderer();
		~UIRenderer();

		void draw(UIFrame& frame);

	private:
		Shader m_shader;

		VertexArray m_vao = {};
		VertexBuffer m_vbo = {};
		IndexBuffer m_ibo = {};
	};

} // MK