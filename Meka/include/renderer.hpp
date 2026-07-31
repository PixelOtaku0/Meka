#pragma once

#include "core.hpp"
#include "assets.hpp"
#include "model.hpp"
#include "texture.hpp"
#include "components.hpp"

#include "graphics/vertexArray.hpp"
#include "graphics/buffer.hpp"
#include "graphics/framebuffer.hpp"

namespace MK {

	constexpr u32 maxLightCount = 1024;		// 1024 lights should take about 64MiB of GPU memory.

	/*
	This struct is used to define how light data should be stored in the lightSBO (light Storage Buffer Object) of which will be sent to the GPU.
	It follows the `std430` packing rules.
	*/
	struct GPULight {

		u32 type				= 0;				// The type of the light (i.e. Directional, Point, or Spot)
		bool enabled			= false;			// Should the light have any influence on the world?

		float spotLightAngle	= 0.0f;				// The half angle of the spot light cone
		float range				= 0.0f;				// The radius of the light volume of the light
		float intensity			= 0.0f;				// the intensity of the light
		vec4 color				= vec4(0.0f);		// the color of the light

		vec4 positionWS			= vec4(0.0f);		// World Space position of the light
		vec4 directionWS		= vec4(0.0f);		// World Space direction of the light
		vec4 positionVS			= vec4(0.0f);		// View Space position of the light
		vec4 directionVS		= vec4(0.0f);		// View Space direction of the light
	};

	// A structure representing a command to draw a single mesh.
	struct DrawCmd {
		u32 id = 0;
		bool selected = false;
		Ref<Model> model = nullptr;													// The model to be rendered.
		TransformComponent transform = {};											// The object's transform.

		DrawCmd() = default;
		DrawCmd(u32 id, Ref<Model> model, const TransformComponent& transform, bool selected);
	};


	struct FrameData {
		vec3 eye = vec3(0.0f);
		mat4 proj = mat4(1.0f);
		mat4 view = mat4(1.0f);
		
		ivec2 minBound = { 0, 0 };
		ivec2 maxBound = { 0, 0 };
	};


	// A renderer for 3D models and meshes.
	class Renderer {
		friend class Application;
	public:
	
		static void begin(const FrameData& data);												// begin render data collection for the frame.
		static void end();																		// end renderer data collection and draw.

		static void submitLight(Entity e);
		static void submitModel(Entity e, bool selected);

		static FrameBuffer* getFrameBuffer();
	
	private:
		static void Init();
		static void Shutdown();

	private:
		Renderer();
		static Renderer* m_instance;

		// `RenderData` to be used and resetted every frame
		vec3 eye = vec3(0.0f);
		mat4 proj = mat4(1.0f);
		mat4 view = mat4(1.0f);

		ivec2 minBound = { 0, 0 };
		ivec2 maxBound = { 0, 0 };
		ivec2 resetSize = { 0, 0 };

		u64 lightCount = 0;
		std::array<GPULight, maxLightCount> lights;

		// Other stuff
		AssetHandle modelShader;																// A handle to a generic model shader.
		std::vector<DrawCmd> drawCommands;														// Stores commands collected during a frame to draw models.
		StorageBuffer lightSBO;																	// Used for sending the light data to the GPU more efficiently.

		// FrameBuffer stuff
		FrameBuffer frameBuffer = {};
	};

} // MK