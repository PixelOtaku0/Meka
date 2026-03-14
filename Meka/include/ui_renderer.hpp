#pragma once

#include "config.hpp"
#include "objects.hpp"
#include "assets.hpp"

namespace MK::UI {

	constexpr i32 texCnt = 16;

	class UIRenderer {
	public:
		UIRenderer();
		~UIRenderer();

		void draw(class UIContext& ctx);

	private:
		VertexArray m_vao;
		VertexBuffer m_vbo;
		IndexBuffer m_ibo;

		AssetHandle m_shaderHandle = {};
	};

} // MK