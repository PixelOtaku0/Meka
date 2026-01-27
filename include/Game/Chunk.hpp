#pragma once

#include <config.hpp>
#include <objects.hpp>
#include <shader.hpp>

namespace MK {

	static constexpr u64 ChuckSize = 16;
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


	// This contains data about a 16x16x16 block region of the world.
	class Chunk {

		// The renderable mesh representation of the chunk.
		struct ChunkMesh {
			ChunkMesh() = default;

			std::array<u32, MaxChunkIndices> m_indexArray;
			std::array<Vertex, MaxChunkVertices> m_vertexArray;

			u32 m_indexCnt = 0;
			u32 m_vertexCnt = 0;

			VertexArray m_vao;
			VertexBuffer m_vbo;
			IndexBuffer m_ibo;

		} m_chunk = {};

	public:
		Chunk() = default;
		Chunk(ivec3 chunkPos);

		void addBlock(ivec3 pos, BlockType block);								// Add a block to the chunk.
		void removeBlock(ivec3 pos);											// Remove a block from the chunk.
		BlockType getBlock(ivec3 pos);											// Get the blocktype at a specific position.
		void draw(mat4 VP, Shader& shader);										// Draw the chunk.

	private:
		ivec3 chunkPos = { 0, 0, 0 };											// The chunks world space 3D grid position.
		std::array<BlockType, ChunkBlockCnt> m_blocks;							// The blocks.
	};

	class Block {
	public:
		Block(vec3 p);

		// Move semantic stuff
		Block(const Block&) = delete;
		Block(Block&& other) noexcept
			: m_position(other.m_position), m_vao(other.m_vao), m_vbo(other.m_vbo), m_ibo(other.m_ibo) {}

		Block& operator=(const Block&) = delete;
		Block& operator=(Block&&) noexcept = default;

		void del();
		void draw(const mat4& VP, Shader& shader);

	private:
		vec3 m_position;
		VertexArray m_vao;
		VertexBuffer m_vbo;
		IndexBuffer m_ibo;
	};

} // MK