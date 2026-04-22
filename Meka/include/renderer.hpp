#pragma once

#include "config.hpp"
#include "camera.hpp"
#include "assets.hpp"
#include "model.hpp"
#include "texture.hpp"
#include "components.hpp"

namespace MK {

	// A structure representing a command to draw a single mesh.
	struct DrawCmd {
		AssetHandle handle = {};													// The asset handle of the model.
		TransformComponent transform = {};											// The object's transform.

		DrawCmd() = default;
		DrawCmd(AssetHandle handle, const TransformComponent& transform);
	};

	// data about the environment as well as the camera needed to render the scene.
	struct RenderScene {

		// Lights
		std::vector<LightComponent> lights;

		// Camera
		mat4 proj = mat4(1.0f);
		mat4 view = mat4(1.0f);
		vec3 viewPos = vec3(0.0f);

	};


	// A renderer for 3D models and meshes.
	class Renderer {
	public:
		Renderer();

		void begin(const RenderScene& sceneData);									// begin render data collection for the frame.
		void end();																	// end renderer data collection and draw.
		void submit(AssetHandle handle, const TransformComponent& transform);		// submit a handle model for rendering.

	private:
		AssetHandle m_ModelShader;													// A handle to the model shader.
		AssetHandle m_CubeMapShader;

		RenderScene m_sceneData;													// Data required to render the scene.
		std::vector<DrawCmd> m_drawCommands;										// Stores commands collected during a frame to draw models.

		// CubeMap OpenGL Wrappers

		Ref<CubeMap> m_cubeMap = nullptr;
		VertexArray m_cubeMapVAO;
		VertexBuffer m_cubeMapVBO;
		IndexBuffer m_cubeMapIBO;
	};

} // MK