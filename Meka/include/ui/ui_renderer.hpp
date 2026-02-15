#pragma once

#include "../config.hpp"
#include "../objects.hpp"
#include "../shader.hpp"
#include "ui_widgets.hpp"
#include "ui_builder.hpp"

namespace MK {

	class UIRenderer {
	public:
		UIRenderer();
		~UIRenderer();

		void draw(std::vector<UIVert> vertices, std::vector<u32> indices);

	private:
		Shader m_shader;

		VertexArray m_vao;
		VertexBuffer m_vbo;
		IndexBuffer m_ibo;
	};

} // MK