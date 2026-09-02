#pragma once

#include <systems/assetManager.hpp>

#include <core.hpp>
#include <model.hpp>
#include <texture.hpp>
#include <components.hpp>
#include <utils.hpp>

#include <graphics/vertexArray.hpp>
#include <graphics/buffers.hpp>
#include <graphics/framebuffer.hpp>

namespace mk {

	// The maximum number of lights to be sent to the GPU via the lightSBO (Storage Buffer Object)
	constexpr u32 maxLightCount = 1024;

	/*
	This struct is used to define how light data should be stored in the lightSBO (light Storage Buffer Object) of which will be sent to the GPU.
	It follows the `std430` packing rules.
	*/
	struct alignas(16) GPULight {
		
		vec4 position			= vec4(0.0f);		// view-space position of the light + 4 byte padding
		vec4 direction			= vec4(0.0f);		// view-space direction of the light + 4 byte padding
		vec4 color				= vec4(0.0f);		// the color of the light + 4 byte padding

		f32 halfAngle			= 0.0f;				// The half angle of the spot light cone
		f32 range				= 0.0f;				// The radius of the light volume of the light
		f32 intensity			= 0.0f;				// the intensity of the light

		u32 type				= 0;				// The type of the light (i.e. Directional, Point, or Spot)
		u32 enabled				= 0;				// Should the light have any influence on the world?

		u32 _pad0				= 0;				// 4-byte padding
		u32 _pad1				= 0;				// 4-byte padding
		u32 _pad2				= 0;				// 4-byte padding

	};
	
	static_assert(sizeof(GPULight) == 80, "Unexpected padding in the `GPULight` struct !!!");
	// static_assert(offsetof(GPULight, position)	== 0,	"member 'position' of the GPULights struct is in the incorrect offset");
	// static_assert(offsetof(GPULight, direction) == 16,	"member 'direction' of the GPULights struct is in the incorrect offset");
	// static_assert(offsetof(GPULight, color)		== 32,	"member 'color' of the GPULights struct is in the incorrect offset");
	// static_assert(offsetof(GPULight, halfAngle) == 48,	"member 'halfAngle' of the GPULights struct is in the incorrect offset");
	// static_assert(offsetof(GPULight, range)		== 52,	"member 'range' of the GPULights struct is in the incorrect offset");
	// static_assert(offsetof(GPULight, intensity) == 56,	"member 'intensity' of the GPULights struct is in the incorrect offset");
	// static_assert(offsetof(GPULight, type)		== 60,	"member 'type' of the GPULights struct is in the incorrect offset");
	// static_assert(offsetof(GPULight, enabled)	== 64,	"member 'enabled' of the GPULights struct is in the incorrect offset");


	// A structure representing a command to draw a single mesh.
	struct DrawCmd {
		u32 id = 0;
		bool selected = false;
		Ref<Model> model = nullptr;													// The model to be rendered.
		TransformComponent transform = {};											// The object's transform.

		DrawCmd() = default;
		DrawCmd(u32 id, Ref<Model> model, const TransformComponent& transform, bool selected);
	};


	// The data required to render a single frame
	struct FrameData {
		f32 near = 0.1f;
		f32 far = 100.0f;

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

		static Renderer* get() { return m_instance; }
	
		static void begin(const FrameData& data);												// begin render data collection for the frame.
		static void end();																		// end renderer data collection and draw.

		static void submitLight(Entity e);														// submit a light for rendering
		static void submitModel(Entity e, bool selected);										// submit a model for rendering

		static FrameBuffer* getFrameBuffer();

		// TODO: Make some API to expose these properly, ormake some API to set rendering targets
	
		FrameBuffer gBuffer = {};																// The G-Buffer or the buffer that will store all the geometric information.
		FrameBuffer lBuffer = {};																// The Lighting Buffer that's used during lighting calucalations.
		FrameBuffer pingpongBuffer[2];															// The ping-pong buffer to be used to perform the gaussian filter for BLOOM
		FrameBuffer outBuffer = {};																// The Output frameBuffer

	private:
		static void Init();
		static void Shutdown();

		void GeometryPass();
		void LightingPass();
		void TransparentPass();
		void PostProcessPass();

	private:
		Renderer();
		static Renderer* m_instance;

		// `FrameData` to be used and resetted every frame
		f32 near = 0.1f;
		f32 far = 100.0f;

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
		AssetHandle lightingShader;
		AssetHandle bloomShader;
		AssetHandle finalizeShader;

		std::vector<DrawCmd> drawCommands;														// Stores commands collected during a frame to draw models.
		StorageBuffer lightSBO;																	// Used for sending the light data to the GPU more efficiently.

		VertexArray  QuadVAO = {};
		VertexBuffer QuadVBO = {};
		IndexBuffer  QuadIBO = {};
		
		VertexArray  sphereVAO = {};
		VertexBuffer sphereVBO = {};
		IndexBuffer	 sphereIBO = {};
		

		// The currently bound frame buffer. This is to avoid binding a frame buffer that is already bound.
		u32 currentBoundFrameBufferHandle = 0;
	};

} // mk