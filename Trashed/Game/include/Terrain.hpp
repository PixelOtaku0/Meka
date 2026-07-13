#pragma once

#include <Meka/Meka.hpp>

namespace MK {

	// Forward declarations
	class Terrain;

	// Constants
	static constexpr i64 renderDist = 4;
	static constexpr u64 ChunkSize = 16;
	static constexpr u64 TileSize = 16;
	static constexpr u64 ChunkBlockCnt = 4096;									// ChunkSize ^ 3 = 4096 blocks

	static constexpr u64 MaxVisibleQuads  = 3072;								// The absolute maximum number of quads the chunk could consist of, This'll happen if every block doesn't have a neighbor, so (8 * 8 * 8) blocks * 6 faces = 3072
	static constexpr u64 MaxChunkIndices  = MaxVisibleQuads * 6;				// The maximum number of visible indices, MaxVisibleQuads * 6
	static constexpr u64 MaxChunkVertices = MaxVisibleQuads * 4;				// The maximum number of visible indices, MaxVisibleQuads * 4
	
	static constexpr i64 terrainTextureSize = 512;								// size of one side of the terrain texture.

	// The block type. TODO: Implement a Block struct to encompass the BlockType as well as a few additional flags like facing direction and all that.
	enum class BlockType : u8 {
		AIR = 0,
		DIRT,
		GRASS,
	};

	// Face directions.
	enum Face : u8 {
		POSITIVE_Z,
		NEGATIVE_Z,
		POSITIVE_Y,
		NEGATIVE_Y,
		POSITIVE_X,
		NEGATIVE_X
	};

	// Face direction vectors.
	static const ivec3 FaceDir[6] {
		{ 0,  0,  1},
		{ 0,  0, -1},
		{ 0,  1,  0},
		{ 0, -1,  0},
		{ 1,  0,  0},
		{-1,  0,  0}
	};


	// A single point in space, use three to represent a triangle. This goes directly to the GPU carrying additional information like the UVs and Normals.
	struct Vertex {
		std::array<f32, 3> position		= { 0.0f, 0.0f, 0.0f };
		std::array<f32, 3> normal		= { 0.0f, 0.0f, 0.0f };
		std::array<f32, 2> uv			= { 0.0f, 0.0f };

		Vertex() = default;
		Vertex(std::array<f32, 3> position, std::array<f32, 3> normal, std::array<f32, 2> uv);
	};

	// Chunk save data
#pragma pack(push, 1)
	struct ChunkSave {
		i32 vertCnt = 0;
		i32 indexCnt = 0;
		std::array<BlockType, ChunkBlockCnt> blocks;
	};
#pragma pack(pop)


	// A struct containing the block data of a 16x16x16 region of the world + it's optimized mesh representation for drawing.
	class Chunk {
		friend class Terrain;

	public:
		Chunk() = default;
		Chunk(vec3 p);

		// Move semantic stuff
		Chunk(const Chunk&) = delete;
		Chunk(Chunk&& other) noexcept
			: m_position(other.m_position), m_vao(other.m_vao), m_vbo(other.m_vbo), m_ibo(other.m_ibo) {}

		Chunk& operator=(const Chunk&) = delete;
		Chunk& operator=(Chunk&&) noexcept = default;

		void del();
		void draw(vec3 viewPos, const mat4& VP, Ref<Shader> shader);

		void add(ivec3 pos, BlockType block);
		void add(i32 x, i32 y, i32 z, BlockType block);
		void remove(ivec3 pos);
		void remove(i32 x, i32 y, i32 z);

		void reconstruct(Terrain& world);

	private:

		// emit face
		void emitFace(ivec3 pos, BlockType type, Face face, AssetHandle handle);

	private:
		vec3 m_position;

		// OpenGL object wrappers
		VertexArray m_vao;
		VertexBuffer m_vbo;
		IndexBuffer m_ibo;

		// Chunk vertex and index data
		std::array<Vertex, MaxChunkVertices> m_vertices;
		u32 m_vertCnt = 0;
		u32 m_indexCnt = 0;

		// flags
		bool m_dirty = false;
		bool m_unload = false;

		bool m_inDirtyQueue = false;
		bool m_inUnloadQueue = false;

		// Chunk block data
		std::array<BlockType, ChunkBlockCnt> m_blocks = { BlockType::AIR };
	};


	// The object that'll contain and manage all the terrain related stuff, like all the chunks, loading and serialization of chunks, etc.
	class Terrain {
	public:

		// Voxel Ray Traversal result
		struct HitTestResult {
			bool hit = false;							// Did the ray hit a voxel?
			f32 distance = 0.0f;						// How far the voxel is from a the ray origin in a particular direction. Assumes 'hit' is true.

			ivec3 blockPos = { 0, 0, 0 };				// The world position of the block. Assumes 'hit' is true.
			ivec3 hitNormal = { 0, 0, 0 };				// The normal of the face that was hit by the ray. Assumes 'hit' is true.
			vec3 hitPoint = { 0.0f, 0.0f, 0.0f };		// The exact world space position of the hit. Assumes 'hit' is true.
		};

	public:
		Terrain();
		~Terrain();

		BlockType getBlock(f32 x, f32 y, f32 z);
		HitTestResult traverseGrid(vec3 ro, vec3 rd, f32 maxDist);

		void add(f32 x, f32 y, f32 z, BlockType type);
		void remove(f32 x, f32 y, f32 z, BlockType type);
		void draw(vec3 viewPos, const mat4& VP);
		void update(vec3 playerPos);

		ivec3 getChunkPos(f32 x, f32 y, f32 z);
		i32 getChunkCnt();


	private:

		// Chunks and Queues
		std::unordered_map<u64, Chunk> m_chunks;
		std::queue<u64> m_dirtyChunks;
		std::queue<u64> m_unloadChunks;

		// Asset Handles
		AssetHandle TerrainShader = {};
		AssetHandle TerrainDiffuseTexture = {};

	private:
		bool loadChunk(str filePath, Chunk& chunk);			// Load chunk from disk
		bool saveChunk(str filePath, Chunk& chunk);			// Save chunk to disk
		bool isInDisk(i32 x, i32 y, i32 z);
	};

} // MK