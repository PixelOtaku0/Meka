#pragma once

#include <array>

#include <core.hpp>
#include <asset_base.hpp>
#include <graphics/buffers.hpp>
#include <graphics/vertexArray.hpp>

namespace mk {
	
	struct MaterialCreateConfig;

	class Material : public Asset {
	public:

		enum class Pipeline {
			DEFERRED,
			FORWARD,
			CUSTOM
		};

		Pipeline pipeline					= Pipeline::DEFERRED;
		
		f32 metallic						= 0.0f;
		f32 roughness						= 0.5f;
		f32 opacity							= 1.0f;
		f32 alphaThreshold					= 0.0f;

		AssetHandle albedoTexture			= {};
		AssetHandle opacityTexture			= {};
		AssetHandle emissiveTexture			= {};
		AssetHandle normalTexture			= {};
		AssetHandle metallicTexture			= {};
		AssetHandle roughnessTexture		= {};
		AssetHandle ambientOcclusionTexture = {};

		vec4 albedoColor					= { 1.0f, 1.0f, 1.0f, 1.00f };
		vec4 emissiveColor					= { 0.0f, 0.0f, 0.0f, 0.00f };
		
		Material() = default;
		static Ref<Material> Create(const MaterialCreateConfig& createConfig);

	};

	struct MaterialCreateConfig {

		Material::Pipeline pipeline = Material::Pipeline::DEFERRED;

		f32 metallic						= 0.0f;
		f32 roughness						= 0.5f;

		f32 opacity							= 1.0f;
		f32 alphaThreshold					= 0.0f;

		AssetHandle albedoTexture			= {};
		AssetHandle opacityTexture			= {};
		AssetHandle emissiveTexture			= {};
		AssetHandle normalTexture			= {};
		AssetHandle metallicTexture			= {};
		AssetHandle roughnessTexture		= {};
		AssetHandle ambientOcclusionTexture = {};

		vec4 albedoColor = { 1.0f, 1.0f, 1.0f, 1.00f };
		vec4 emissiveColor = { 0.0f, 0.0f, 0.0f, 0.00f };
	};

	// Info needed to load a Model from disk.
	struct ModelLoadConfig {

	};

	// A point in space with an X, Y, and Z coordinate plus some extra information.
	struct Vertex3D {
		std::array<f32, 3> position = { 0.0f, 0.0f, 0.0f };
		std::array<f32, 3> tangent = { 0.0f, 0.0f, 0.0f };
		std::array<f32, 3> bitangent = { 0.0f, 0.0f, 0.0f };
		std::array<f32, 3> normal = { 0.0f, 0.0f, 0.0f };
		std::array<f32, 2> uv = { 0.0f, 0.0f };

		Vertex3D() = default;
	};

	// Contains all the information needed to draw a mesh, this includes the vertices, indicies, textures, etc.
	class Mesh {
		friend class Model;
		friend class Renderer;
	public:
		Mesh() = default;
		~Mesh() = default;
        Mesh(const Mesh&) = delete;
        Mesh& operator=(const Mesh&) = delete;
        Mesh(Mesh&& other) noexcept = default;
        Mesh& operator=(Mesh&& other) noexcept = default;

		void setupMesh();

		// The material of the mesh.
		str name = "";
		AssetHandle material = {};

		std::vector<Vertex3D> vertices;
		std::vector<u32> indices;

		Ref<VertexArray> vao =	nullptr;
		Ref<VertexBuffer> vbo = nullptr;
		Ref<IndexBuffer> ibo =	nullptr;
	};

	// A collection of meshes that make up a renderable
	class Model : public Asset {
		friend class Renderer;
	public:
		Model() = default;

		// load scene data from a model file (glTF, glB, FBX, obj, etc.) from disk.
		static Ref<Model> Load(const path& modelPath, const ModelLoadConfig& loadConfig);

		// get the meshes
		std::vector<Mesh>& getMeshes() { return meshes; }
		const std::vector<Mesh>& getMeshes() const { return meshes; }
		
	private:
		std::vector<Mesh> meshes;
	};

} // mk