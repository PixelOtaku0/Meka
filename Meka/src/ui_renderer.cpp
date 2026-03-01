#include <ui/ui_renderer.hpp>
#include <window.hpp>
#include <assets.hpp>

// Flat color shader for the UI elements
const char* vertSrc = R"(
	#version 430 core
	layout (location = 0) in vec2 aPos;
	layout (location = 1) in vec2 aUV;
	layout (location = 2) in vec4 aColor;
	layout (location = 3) in vec4 aRect;
	layout (location = 4) in float aTexID;
	layout (location = 5) in float aRounding;

	layout (location = 0) out vec2  UV;
	layout (location = 1) out vec4  Color;
	layout (location = 2) out vec4  Rect;
	layout (location = 3) out float TexID;
	layout (location = 4) out float Rounding;

	void main() {
		gl_Position = vec4(aPos, 0.0, 1.0);

		UV = aUV;
		Color = aColor;
		Rect = aRect;
		TexID = aTexID;
		Rounding = aRounding;
	}
)";
const char* fragSrc = R"(
	#version 430 core

	layout (location = 0) in vec2  UV;
	layout (location = 1) in vec4  Color;
	layout (location = 2) in vec4  Rect;
	layout (location = 3) in float TexID;
	layout (location = 4) in float Rounding;

	layout (location = 0) out vec4 fragCol;

	uniform sampler2D[16] u_textures;

	void main() {
		fragCol = vec4(Color.rgb, Color.a * texture(u_textures[int(TexID)], UV).r);
	}
)";

namespace MK::UI {

	UIRenderer::UIRenderer() {

		// setup OpenGL objects.
		m_vao.bind();

		m_vbo.bind();
		m_vbo.setData(maxUIVertCnt * sizeof(UIVert));
		m_vbo.setLayout({
			AttribType::FLOAT2,
			AttribType::FLOAT2,
			AttribType::FLOAT4,
			AttribType::FLOAT4,
			AttribType::FLOAT1,
			AttribType::FLOAT1
		});

		m_ibo.bind();
		m_ibo.setData(maxUIIndexCnt * sizeof(u32));

		m_vao.unbind();

		// setup shader.
		m_shader.create_from_src(vertSrc, fragSrc);
	}
	UIRenderer::~UIRenderer() {
		// Delete OpenGL objects
		m_vao.del();
		m_vbo.del();
		m_ibo.del();
	}

	void UIRenderer::draw(UIContext& ctx) {

		// Bind the shader.
		if (!ctx.frames.empty()) m_shader.bind();

		// Draw every frame.
		for (auto& frame : ctx.frames) {

			// Bind OpenGL objects.
			m_vao.bind();
			m_vbo.bind();
			m_ibo.bind();

			// Upload Vertices and Indices
			m_vbo.updData(frame.vertCnt * sizeof(UIVert), frame.vertices.data());
			m_ibo.updData(frame.indexCnt * sizeof(u32), frame.indices.data());

			// Set uniforms then draw.
			for (i32 i = 0; i < texCnt; i++) {
				m_shader.SetTexture("u_textures[" + std::to_string(i) + "]", frame.textures[i], i);
			}
			glDrawElements(GL_TRIANGLES, frame.indexCnt, GL_UNSIGNED_INT, (void*)0);
			m_vao.unbind();
		}

	}

} // MK