#pragma once

#include <systems/assetManager.hpp>

#include <core.hpp>
#include <model.hpp>
#include <graphics/texture.hpp>
#include <components.hpp>
#include <utils.hpp>

#include <graphics/vertexArray.hpp>
#include <graphics/buffers.hpp>
#include <graphics/framebuffer.hpp>

namespace mk {
	
	struct LineVertex {
		vec3 pos = vec3(0.0f);
		vec3 col = vec3(1.0f);
	};
	constexpr u64 MAX_LINE_COUNT		= 10240u;
	constexpr u64 MAX_LINE_VERTEX_COUNT	= MAX_LINE_COUNT * 2;

	// The maximum number of lights to be sent to the GPU via the lightSBO (Storage Buffer Object)
	constexpr u32 maxLightCount = 1024;

	/*
	This struct is used to define how light data should be stored in the lightSBO (light Storage Buffer Object) of which will be sent to the GPU.
	It follows the `std430` packing rules.
	*/
	struct alignas(16) GPULight {

		vec4 positionW	= vec4(0.0f);		// world-space position of the light
		vec4 directionW = vec4(0.0f);		// world-space direction of the light

		vec4 position	= vec4(0.0f);		// view-space position of the light
		vec4 direction	= vec4(0.0f);		// view-space direction of the light

		vec4 color		= vec4(0.0f);		// the color of the light + 4 byte padding

		f32 halfAngle	= 0.0f;				// The half angle of the spot light cone
		f32 range		= 0.0f;				// The radius of the light volume of the light
		f32 intensity	= 0.0f;				// the intensity of the light

		u32 type		= 0;				// The type of the light (i.e. Directional, Point, or Spot)
		u32 enabled		= 0;				// Should the light have any influence on the world?

		u32 _pad0		= 0;				// 4-byte padding
		u32 _pad1		= 0;				// 4-byte padding
		u32 _pad2		= 0;				// 4-byte padding

	};
	static_assert(sizeof(GPULight) == 112, "Unexpected padding in the `GPULight` struct !!!");


	// A structure representing a command to draw a single mesh. TODO: Improve this somehow
	struct DrawCmd {
		u32 id = 0;
		Mesh* mesh = nullptr;
		TransformComponent transform = {};
	};


	// The data required to render a single frame
	struct FrameData {

		f32 near = 0.1f;
		f32 far = 100.0f;

		f32 exposure = 1.0f;
		f32 gamma	 = 2.2f;

		ivec2 minBound = ivec2(0u);
		ivec2 maxBound = ivec2(0u);

		vec3 eye = vec3(0.0f);
		mat4 proj = mat4(1.0f);
		mat4 view = mat4(1.0f);
	};


	// A renderer for 3D models and meshes.
	class Renderer {
		friend class Application;
	public:

		static Renderer* get() { return m_instance; }											// TODO: remove this
	
		static void begin(const FrameData& data);												// begin render data collection for the frame.
		static void end();																		// end renderer data collection and draw.

		static void submitLight(Entity e);														// submit a light for rendering
		static void submitModel(Entity e, bool selected);										// submit a model for rendering

		static void drawLine(vec3 s, vec3 e, vec3 col = vec3(1.0f));

		/*
		get and array of entity IDs from the entity ID FBO within a rect defined by x, y, w, and h where:
			@param x is the left of the rect
			@param y is the top of the rect
			@param w is the width of the rect
			@param h is the height of the rect

			NB: the position (x, y) is relative to the topleft of the window like in most 2D rendering APIs
		*/
		static std::vector<u32> getIDs(i32 x, i32 y, i32 w, i32 h);

		static FrameBuffer* getFrameBuffer();

		// TODO: Make some API to expose these properly, or make some API to set rendering targets
	
		// Frame Buffer Objects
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
		Renderer() = default;
		static Renderer* m_instance;

		bool active = false;

		// Data required to render the frame
		FrameData data	= {};
		ivec2 minBound	= { 1, 1 };
		ivec2 maxBound	= { 1, 1 };
		ivec2 resetSize = { 0, 0 };

		// Light data
		u64 lightCount = 0;
		u64 directLightCount = 0;
		std::array<GPULight, maxLightCount> lights;
		StorageBuffer lightSBO;																	// Used for sending the light data to the GPU more efficiently.
		
		// Shaders
		AssetHandle modelShader;																// A handle to a generic model shader.

		AssetHandle lineShader;

		AssetHandle bloomShader;
		AssetHandle postProcessShader;
		AssetHandle directLightShader;															// A handle to the shader that will be used for rendering the direct lighting using a fullscreen quad
		AssetHandle lightVolumeShader;															// A handle to the shader that will be used to render light volumes


		// Mesh Draw Commands
		std::deque<DrawCmd> deferredCmdQueue;
		std::deque<DrawCmd> forwardCmdQueue;
		std::deque<DrawCmd> customCmdQueue;


		// Fullscreen quad mesh
		VertexArray  quadVAO = {};
		VertexBuffer quadVBO = {};
		IndexBuffer  quadIBO = {};
		u32 quadIndexCount = 0u;

		
		// LightVolume sphere mesh
		VertexArray  sphereVAO = {};
		VertexBuffer sphereVBO = {};
		IndexBuffer	 sphereIBO = {};
		u32 sphereIndexCount = 0u;


		// LineBatch buffer
		VertexArray	 linesVAO = {};
		VertexBuffer linesVBO = {};

		u32 lineVertexCount = 0u;
		std::array<LineVertex, MAX_LINE_VERTEX_COUNT> lineVerts;
		
	};

} // mk