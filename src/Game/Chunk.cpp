#include <Game/Chunk.hpp>
#include <cstring>


// Block Face data


namespace MK {

	// Flattened 3D Access.
	static u32 IndexFrom3D(ivec3 _3DPosition) {
		return _3DPosition.x + (ChuckSize * _3DPosition.y) + (ChuckSize * ChuckSize * _3DPosition.z);
	}

	Vertex::Vertex(std::array<f32, 3> position, std::array<f32, 2> uv)
		: position(position), uv(uv) {}


	Chunk::Chunk() {
		// All the blocks in the chunk are gonna be air
		m_blocks.fill(BlockType::AIR);
	}
	Chunk::Chunk(std::array<BlockType, ChuckSize* ChuckSize* ChuckSize> blocks)
		:m_blocks(blocks) {}

	void Chunk::AddBlock(ivec3 pos, BlockType block) {
		m_blocks[IndexFrom3D(pos)] = block;
	}
	void Chunk::RemoveBlock(ivec3 pos) {
		m_blocks[IndexFrom3D(pos)] = BlockType::AIR;
	}

} // MK