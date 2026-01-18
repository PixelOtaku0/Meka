#include <Game/Chunk.hpp>


// Block Face data


namespace MK {

	// Flattened 3D Access.
	static u32 IndexFrom3D(ivec3 _3DPosition) {
		return _3DPosition.x + (ChuckSize * _3DPosition.y) + (ChuckSize * ChuckSize * _3DPosition.z);
	}


	Chunk::Chunk() {

	}
	Chunk::~Chunk() {

	}

	void Chunk::AddBlock(ivec3 pos, BlockType block) {
		m_blocks[IndexFrom3D(pos)] = block;
	}
	void Chunk::RemoveBlock(ivec3 pos) {
		m_blocks[IndexFrom3D(pos)] = BlockType::AIR;
	}

} // MK