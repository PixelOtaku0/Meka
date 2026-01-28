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



	class Chunk {
	public:
		Chunk(vec3 p);

		// Move semantic stuff
		Chunk(const Chunk&) = delete;
		Chunk(Chunk&& other) noexcept
			: m_position(other.m_position), m_vao(other.m_vao), m_vbo(other.m_vbo), m_ibo(other.m_ibo) {}

		Chunk& operator=(const Chunk&) = delete;
		Chunk& operator=(Chunk&&) noexcept = default;

		void del();
		void draw(const mat4& VP, Shader& shader);

		void add(ivec3 pos, BlockType block);
		void remove(ivec3 pos);

	private:

	private:
		vec3 m_position;

		VertexArray m_vao;
		VertexBuffer m_vbo;
		IndexBuffer m_ibo;

		u32 vertCnt = 24;
		u32 indexCnt = 36;

		std::array<BlockType, ChunkBlockCnt> m_blocks;
	};

} // MK