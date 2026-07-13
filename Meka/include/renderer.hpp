#pragma once

#include "core.hpp"
#include "camera.hpp"
#include "assets.hpp"
#include "model.hpp"
#include "texture.hpp"
#include "components.hpp"

#include "graphics/vertexArray.hpp"
#include "graphics/buffer.hpp"

namespace MK {

	// A structure representing a command to draw a single mesh.
	struct DrawCmd {
		u32 id = 0;
		bool selected = false;
		AssetHandle handle = {};													// The asset handle of the model.
		TransformComponent transform = {};											// The object's transform.

		DrawCmd() = default;
		DrawCmd(u32 id, AssetHandle handle, const TransformComponent& transform, bool outline);
	};

	// data about the environment as well as the camera needed to render the scene.
	// TODO: Rename this, or create an environment component like in Godot. Also, I wanna add the sundirection here.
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
		static void Init();
		static void Shutdown();

		static void begin(const RenderScene& sceneData);																// begin render data collection for the frame.
		static void end();																								// end renderer data collection and draw.
		static void submit(u32 id, AssetHandle handle, const TransformComponent& transform, bool selected = false);		// submit a handle model for rendering.

		static void clear();

	private:
		Renderer();
		static Renderer* m_instance;

		AssetHandle m_ModelShader;																	// A handle to a generic model shader.
		AssetHandle m_SkyBoxShader;																	// A handle to the skybox shader.
		AssetHandle m_GridShader;																	// A handle to the grid shader.

		RenderScene m_sceneData;																	// Data required to render the scene.
		std::vector<DrawCmd> m_drawCommands;														// Stores commands collected during a frame to draw models.

		// Environment stuff
		_VertexArray m_skyBoxVAO;
		_VertexBuffer m_skyBoxVBO;
		_IndexBuffer m_skyBoxIBO;
		
		_VertexArray m_gridVAO;
		_VertexBuffer m_gridVBO;
		_IndexBuffer m_gridIBO;
	};

} // MK