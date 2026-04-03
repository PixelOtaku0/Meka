#include <ui_renderer.hpp>
#include <ui_builder.hpp>

#include <window.hpp>
#include <assets.hpp>
#include <shader.hpp>


namespace MK::UI {

	UIRenderer::UIRenderer() {

		// setup OpenGL objects.
		m_vao.bind();

		m_vbo.bind();
		m_vbo.setData(maxUIVertCnt * sizeof(UIVert));
		m_vbo.setLayout({
			AttribType::FLOAT2,		// Position
			AttribType::FLOAT2,		// UV
			AttribType::FLOAT4,		// Color
			AttribType::FLOAT4,		// Rect
			AttribType::FLOAT1,		// TexID
			AttribType::FLOAT1		// Rounding
		});

		m_ibo.bind();
		m_ibo.setData(maxUIIndexCnt * sizeof(u32));

		m_vao.unbind();

		// create shader
		ShaderCreateConfig createConfig = {};

		createConfig.vertSrc = R"(
			#version 430 core

			layout (location = 0) in vec2 aPos;
			layout (location = 1) in vec2 aUV;
			layout (location = 2) in vec4 aColor;
			layout (location = 3) in vec4 aRect;
			layout (location = 4) in float aTexID;
			layout (location = 5) in float aRounding;

			layout (location = 0) out vec2  Pos;
			layout (location = 1) out vec2  UV;
			layout (location = 2) out vec4  Color;
			layout (location = 3) out vec4  Rect;
			layout (location = 4) out float TexID;
			layout (location = 5) out float Rounding;

			uniform vec2 u_WindowSize;

			void main() {
				gl_Position = vec4(aPos, 0.0, 1.0);
		
				Pos = (vec2(aPos.x, -aPos.y) * 0.5 + 0.5) * u_WindowSize - (aRect.xy + aRect.zw * 0.5);
				UV = aUV;
				Color = aColor;
				Rect = aRect;
				TexID = aTexID;
				Rounding = aRounding;
			}
		)";

		createConfig.fragSrc = R"(
			#version 430 core

			layout (location = 0) in vec2  Pos;
			layout (location = 1) in vec2  UV;
			layout (location = 2) in vec4  Color;
			layout (location = 3) in vec4  Rect;
			layout (location = 4) in float TexID;
			layout (location = 5) in float Rounding;

			layout (location = 0) out vec4 fragCol;

			uniform sampler2D[16] u_textures;

			float roundingSDF(vec2 p, vec2 s, float r) {
				vec2 q = abs(p) - (s * 0.5) + r;
				float d = length(max(q, 0.0)) + min(max(q.x, q.y), 0.0) - r;
				float a = 1.0 - smoothstep(0.0, fwidth(d), d);
				return a;
			}

			void main() {
				if (int(TexID) == 0) {
					fragCol = vec4(Color.rgb, Color.a * texture(u_textures[int(TexID)], UV).r * roundingSDF(Pos, Rect.zw, Rounding));
				} else {
					fragCol = texture(u_textures[int(TexID)], UV).rgba * Color;
				}
			}
		)";

		// TODO: Think of something else besides this, This could be rather problematic
		m_shaderHandle = AssetManager::getHandle("UIRendererShader");
		if (!m_shaderHandle) m_shaderHandle = AssetManager::makeShader("UIRendererShader", createConfig);
	}
	UIRenderer::~UIRenderer() {
		// Delete OpenGL objects
		m_vao.del();
		m_vbo.del();
		m_ibo.del();
	}

	void UIRenderer::draw(UIContext& ctx) {

		if (!ctx.frames.empty() && (bool)m_shaderHandle) {

			// Bind the shader.
			Ref<Shader> shader = AssetManager::getShader(m_shaderHandle);
			shader->bind();
			shader->SetVec2("u_WindowSize", Window::getSize());

			// Draw every frame.
			for (auto& frame : ctx.frames) {

				// std::cout << "frames: " << ctx.frames.size() << std::endl;

				if (frame.indexCnt >= 3) {

					// Bind OpenGL objects.
					m_vao.bind();
					m_vbo.bind();
					m_ibo.bind();

					// Upload Vertices and Indices
					m_vbo.updData(frame.vertCnt * sizeof(UIVert), frame.vertices.data());
					m_ibo.updData(frame.indexCnt * sizeof(u32), frame.indices.data());

					// Set uniforms then draw.
					for (i32 i = 0; i < texCnt; i++) {
						shader->SetTexture("u_textures[" + std::to_string(i) + "]", frame.textures[i], i);
					}
					glDrawElements(GL_TRIANGLES, frame.indexCnt, GL_UNSIGNED_INT, (void*)0);
					m_vao.unbind();

				}
			}
		}
	}
} // MK