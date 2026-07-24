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

	constexpr u32 maxLights = 1024;		// 1024 lights should take about 64MiB of GPU memory.

	// A structure representing a command to draw a single mesh.
	struct DrawCmd {
		u32 id = 0;
		bool selected = false;
		Ref<Model> model = nullptr;													// The model to be rendered.
		TransformComponent transform = {};											// The object's transform.

		DrawCmd() = default;
		DrawCmd(u32 id, Ref<Model> model, const TransformComponent& transform, bool selected);
	};

	/*
	Contains all the data required to render stuff
	*/
	struct RenderData {

		// The lights in the scene
		std::vector<LightComponent> lights;

		// The camera data
		mat4 proj = mat4(1.0f);
		mat4 view = mat4(1.0f);
		vec3 viewPos = vec3(0.0f);
	};


	// A renderer for 3D models and meshes.
	class Renderer {
	public:
		static void Init();
		static void Shutdown();

		static void begin();																							// begin render data collection for the frame.
		static void end(const RenderData& data);																		// end renderer data collection and draw.
		static void submit(u32 id, AssetHandle handle, const TransformComponent& transform, bool selected = false);		// submit a handle model for rendering.

		static void clear();

	private:
		Renderer();
		static Renderer* m_instance;

		AssetHandle m_modelShader;																	// A handle to a generic model shader.
		std::vector<DrawCmd> m_drawCommands;														// Stores commands collected during a frame to draw models.
		StorageBuffer m_lightSBO;																	// Used for sending the light data to the GPU more efficiently.
	};

} // MK