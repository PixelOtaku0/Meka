#pragma once

#include <config.hpp>
#include <objects.hpp>

namespace MK {

	static constexpr u32 ChuckSize = 16;
	static constexpr u32 ChunkBlockCnt = ChuckSize * ChuckSize * ChuckSize;		// 16 * 16 * 16 = 4096 blocks

	enum class BlockType : u8 {
		AIR = 0,
		DIRT,
	};


	struct Vertex {
		std::array<f32, 3> position		= { 0.0f, 0.0f, 0.0f };
		std::array<f32, 2> uv			= { 0.0f, 0.0f };

		Vertex() = default;
		Vertex(std::array<f32, 3> position, std::array<f32, 2> uv);
	};


	struct Chunk {
		Chunk();
		Chunk(std::array<BlockType, ChuckSize* ChuckSize* ChuckSize> blocks);

		void AddBlock(ivec3 pos, BlockType block);		// Add a block to the chunk.
		void RemoveBlock(ivec3 pos);					// Remove a block from the chunk.

	private:
		ivec2 m_chunkPosition = { 0, 0 };
		std::array<BlockType, ChuckSize * ChuckSize * ChuckSize> m_blocks;
	};

} // MK