#pragma once

#include <config.hpp>
#include <objects.hpp>
#include <shader.hpp>

#include <texture.hpp>

namespace MK {

	static constexpr u64 ChunkSize = 16;
	static constexpr u64 ChunkBlockCnt = 4096;									// ChunkSize ^ 3 = 4096 blocks

	static constexpr u64 MaxVisibleQuads  = 1536;								// The maximum number of visible quads, 6 * (16 * 16)
	static constexpr u64 MaxChunkIndices  = 9216;								// The maximum number of visible indices, MaxVisibleQuads * 6
	static constexpr u64 MaxChunkVertices = 6144;								// The maximum number of visible indices, MaxVisibleQuads * 4


	enum class BlockType : u8 {
		AIR = 0,
		DIRT,
	};


	struct Vertex {
		std::array<f32, 3> position		= { 0.0f, 0.0f, 0.0f };
		std::array<f32, 3> normal		= { 0.0f, 0.0f, 0.0f };
		std::array<f32, 2> uv			= { 0.0f, 0.0f };

		Vertex() = default;
		Vertex(std::array<f32, 3> position, std::array<f32, 3> normal, std::array<f32, 2> uv);
	};


	class Chunk {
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
		void draw(vec3 viewPos, const mat4& VP, Shader& shader);

		void add(ivec3 pos, BlockType block);
		void remove(ivec3 pos);

		void reconstruct();
		bool dirty() const;

	private:

		enum class BlockFace : u8 {
			POSITIVE_Z,						// Front
			NEGATIVE_Z,						// Back
			POSITIVE_X,						// Left
			NEGATIVE_X,						// Right
			POSITIVE_Y,						// Up
			NEGATIVE_Y						// Down
		};

		// emit face
		void emitFace(ivec3 pos, BlockFace face);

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
		bool m_dirty = false;

		// Chunk block data
		std::array<BlockType, ChunkBlockCnt> m_blocks;
	};


	class Terrain {
	public:
		Terrain() = default;

	private:
		std::unordered_map<u64, Chunk> m_chunks;
	};

} // MK