#include <Game/Chunk.hpp>
#include <glad/glad.h>
#include <cstring>

#include <assets.hpp>

namespace MK {

	// static stuff
	static std::array<u32, MaxChunkIndices> chunkIndices = {};
	static bool chunkIndicesInitialized = false;

	// Flattened 3D Access.
	static u32 IndexFrom3D(ivec3 _3DPosition) {
		return _3DPosition.x + (ChunkSize * _3DPosition.y) + (ChunkSize * ChunkSize * _3DPosition.z);
	}
	static u32 IndexFrom3D(i32 x, i32 y, i32 z) {
		return static_cast<i32>(x + (ChunkSize * y) + (ChunkSize * ChunkSize * z));
	}

	// Vertex
	Vertex::Vertex(std::array<f32, 3> position, std::array<f32, 3> normal, std::array<f32, 2> uv) : position(position), normal(normal), uv(uv) {}

	// Chunk
	Chunk::Chunk(vec3 p) : m_position(p) {

		// initialize the m_blocks array to be filled with air.
		m_blocks.fill(BlockType::AIR);

		// this should only happen once per program excecution.
		if (!chunkIndicesInitialized) {
			u32 bakedIndices = 0;

			// bake chunk indices.
			for (u32 q = 0; q < MaxVisibleQuads; q++) {

				// triangle 1
				chunkIndices[bakedIndices++] = (q * 4) + 0;
				chunkIndices[bakedIndices++] = (q * 4) + 1;
				chunkIndices[bakedIndices++] = (q * 4) + 2;

				// triangle 2
				chunkIndices[bakedIndices++] = (q * 4) + 2;
				chunkIndices[bakedIndices++] = (q * 4) + 3;
				chunkIndices[bakedIndices++] = (q * 4) + 0;
			}

			// set chunk initialized flag
			chunkIndicesInitialized = true;
		}

		// Set up OpenGL object wrappers.
		m_vao.bind();

		m_vbo.setData(MaxChunkVertices * sizeof(Vertex));
		m_vbo.setLayout({
			AttribType::FLOAT3,			// Position
			AttribType::FLOAT3,			// Normal
			AttribType::FLOAT2			// UV
		});

		m_ibo.setData(chunkIndices.data(), sizeof(chunkIndices));

		m_vao.unbind();

		add(ivec3(0), BlockType::DIRT);
		add(ivec3(1), BlockType::DIRT);
		add(ivec3(2), BlockType::DIRT);

	}

	void Chunk::add(ivec3 pos, BlockType block) {

		// bounds check
		if ((0 <= pos.x && pos.x <= 15 && 0 <= pos.y && pos.y <= 15 && 0 <= pos.z && pos.z <= 15) != true) return;

		// add block and set dirty flag.
		m_blocks[IndexFrom3D(pos)] = BlockType::DIRT;
		m_dirty = true;
	}
	void Chunk::remove(ivec3 pos) {

		// bounds check
		if (0 <= pos.x && pos.x <= 15 && 0 <= pos.y && pos.y <= 15 && 0 <= pos.z && pos.z <= 15) {
			m_blocks[IndexFrom3D(pos)] = BlockType::AIR;
		}
	}

	void Chunk::draw(vec3 viewPos, const mat4& VP, Shader& shader) {

		vec3 chunkPos = {
			ChunkSize * m_position.x,
			ChunkSize * m_position.y,
			ChunkSize * m_position.z
		};
		mat4 model = glm::translate(mat4(1.0f), chunkPos);

		shader.SetMat4("u_M", model);
		shader.SetVec3("u_ViewPos", viewPos);

		m_vao.bind();
		m_ibo.bind();
		glDrawElements(GL_TRIANGLES, m_indexCnt, GL_UNSIGNED_INT, (const void*)0);
		m_vao.unbind();
	}

	bool Chunk::dirty() const {
		return m_dirty;
	}

	void Chunk::del() {

		// Delete OpenGL wrappers
		m_ibo.del();
		m_vbo.del();
		m_vao.del();
	}


	void Chunk::reconstruct() {
		if (m_dirty) {

			// reset everything.
			m_vertCnt = m_indexCnt = 0;
			
			// go through every block in the m_blocks array
			for (i32 z = 0; z < ChunkSize; z++) {
				for (i32 y = 0; y < ChunkSize; y++) {
					for (i32 x = 0; x < ChunkSize; x++) {

						// if the current block isn't air, emit the faces.
						if (m_blocks[IndexFrom3D(x, y, z)] != BlockType::AIR) {

							// emit block faces. TODO: think of a way to get the neighboring chunks, for now the faces between chunks will be filled

							// Z axis
							if (0 <= (x) && (x) <= 15 && 0 <= (y) && (y) <= 15 && 0 <= (z + 1) && (z + 1) <= 15) {
								if (m_blocks[IndexFrom3D(x, y, z + 1)] == BlockType::AIR) {
									emitFace(ivec3(x, y, z), BlockFace::POSITIVE_Z);
								}
							}
							else emitFace(ivec3(x, y, z), BlockFace::POSITIVE_Z);

							if (0 <= (x) && (x) <= 15 && 0 <= (y) && (y) <= 15 && 0 <= (z - 1) && (z - 1) <= 15) {
								if (m_blocks[IndexFrom3D(x, y, z - 1)] == BlockType::AIR) {
									emitFace(ivec3(x, y, z), BlockFace::NEGATIVE_Z);
								}
							}
							else emitFace(ivec3(x, y, z), BlockFace::NEGATIVE_Z);


							// Y axis
							if (0 <= (x) && (x) <= 15 && 0 <= (y + 1) && (y + 1) <= 15 && 0 <= (z) && (z) <= 15) {
								if (m_blocks[IndexFrom3D(x, y + 1, z)] == BlockType::AIR) {
									emitFace(ivec3(x, y, z), BlockFace::POSITIVE_Y);
								}
							}
							else emitFace(ivec3(x, y, z), BlockFace::POSITIVE_Y);

							if (0 <= (x) && (x) <= 15 && 0 <= (y - 1) && (y - 1) <= 15 && 0 <= (z) && (z) <= 15) {
								if (m_blocks[IndexFrom3D(x, y - 1, z)] == BlockType::AIR) {
									emitFace(ivec3(x, y, z), BlockFace::NEGATIVE_Y);
								}
							}
							else emitFace(ivec3(x, y, z), BlockFace::NEGATIVE_Y);


							// X axis
							if (0 <= (x + 1) && (x + 1) <= 15 && 0 <= (y) && (y) <= 15 && 0 <= (z) && (z) <= 15) {
								if (m_blocks[IndexFrom3D(x + 1, y, z)] == BlockType::AIR) {
									emitFace(ivec3(x, y, z), BlockFace::POSITIVE_X);
								}
							}
							else emitFace(ivec3(x, y, z), BlockFace::POSITIVE_X);

							if (0 <= (x - 1) && (x - 1) <= 15 && 0 <= (y) && (y) <= 15 && 0 <= (z) && (z) <= 15) {
								if (m_blocks[IndexFrom3D(x - 1, y, z)] == BlockType::AIR) {
									emitFace(ivec3(x, y, z), BlockFace::NEGATIVE_X);
								}
							}
							else emitFace(ivec3(x, y, z), BlockFace::NEGATIVE_X);
						}
					}
				}
			}

			// upload the vertices to the dynamic vertex buffer.
			m_vao.bind();
			m_vbo.updData(
				m_vertCnt * sizeof(Vertex),
				m_vertices.data()
			);
			m_vao.unbind();

			// toggle dirty flag
			m_dirty = false;
		}
	}

	void Chunk::emitFace(ivec3 pos, BlockFace face) {

		// checks
		if ((0 <= pos.x && pos.x <= 15 && 0 <= pos.y && pos.y <= 15 && 0 <= pos.z && pos.z <= 15) != true) return;
		if ((m_vertCnt + 4) >= MaxChunkVertices || (m_indexCnt + 6) >= MaxChunkIndices) return;

		// TODO: implement a UV thingy for texture atlases
		// ...

		// Push the appropriate face and increment vertex count.
		switch (face) {
		case BlockFace::POSITIVE_Z:
			m_vertices[m_vertCnt++] = Vertex({ pos.x + 0.0f,  pos.y + 0.0f,  pos.z + 1.0f }, { 0.0f,  0.0f,  1.0f }, { 0.0f,  0.0f });
			m_vertices[m_vertCnt++] = Vertex({ pos.x + 1.0f,  pos.y + 0.0f,  pos.z + 1.0f }, { 0.0f,  0.0f,  1.0f }, { 0.0f,  1.0f });
			m_vertices[m_vertCnt++] = Vertex({ pos.x + 1.0f,  pos.y + 1.0f,  pos.z + 1.0f }, { 0.0f,  0.0f,  1.0f }, { 1.0f,  1.0f });
			m_vertices[m_vertCnt++] = Vertex({ pos.x + 0.0f,  pos.y + 1.0f,  pos.z + 1.0f }, { 0.0f,  0.0f,  1.0f }, { 1.0f,  0.0f });
			break;
		case BlockFace::NEGATIVE_Z:
			m_vertices[m_vertCnt++] = Vertex({ pos.x + 1.0f,  pos.y + 0.0f,  pos.z + 0.0f }, { 0.0f,  0.0f, -1.0f }, { 0.0f,  0.0f });
			m_vertices[m_vertCnt++] = Vertex({ pos.x + 0.0f,  pos.y + 0.0f,  pos.z + 0.0f }, { 0.0f,  0.0f, -1.0f }, { 0.0f,  1.0f });
			m_vertices[m_vertCnt++] = Vertex({ pos.x + 0.0f,  pos.y + 1.0f,  pos.z + 0.0f }, { 0.0f,  0.0f, -1.0f }, { 1.0f,  1.0f });
			m_vertices[m_vertCnt++] = Vertex({ pos.x + 1.0f,  pos.y + 1.0f,  pos.z + 0.0f }, { 0.0f,  0.0f, -1.0f }, { 1.0f,  0.0f });
			break;
		case BlockFace::POSITIVE_X:
			m_vertices[m_vertCnt++] = Vertex({ pos.x + 1.0f,  pos.y + 0.0f,  pos.z + 1.0f }, { 1.0f,  0.0f,  0.0f }, { 0.0f,  0.0f });
			m_vertices[m_vertCnt++] = Vertex({ pos.x + 1.0f,  pos.y + 0.0f,  pos.z + 0.0f }, { 1.0f,  0.0f,  0.0f }, { 0.0f,  1.0f });
			m_vertices[m_vertCnt++] = Vertex({ pos.x + 1.0f,  pos.y + 1.0f,  pos.z + 0.0f }, { 1.0f,  0.0f,  0.0f }, { 1.0f,  1.0f });
			m_vertices[m_vertCnt++] = Vertex({ pos.x + 1.0f,  pos.y + 1.0f,  pos.z + 1.0f }, { 1.0f,  0.0f,  0.0f }, { 1.0f,  0.0f });
			break;
		case BlockFace::NEGATIVE_X:
			m_vertices[m_vertCnt++] = Vertex({ pos.x + 0.0f,  pos.y + 0.0f,  pos.z + 0.0f }, { -1.0f,  0.0f,  0.0f }, { 0.0f,  0.0f });
			m_vertices[m_vertCnt++] = Vertex({ pos.x + 0.0f,  pos.y + 0.0f,  pos.z + 1.0f }, { -1.0f,  0.0f,  0.0f }, { 0.0f,  1.0f });
			m_vertices[m_vertCnt++] = Vertex({ pos.x + 0.0f,  pos.y + 1.0f,  pos.z + 1.0f }, { -1.0f,  0.0f,  0.0f }, { 1.0f,  1.0f });
			m_vertices[m_vertCnt++] = Vertex({ pos.x + 0.0f,  pos.y + 1.0f,  pos.z + 0.0f }, { -1.0f,  0.0f,  0.0f }, { 1.0f,  0.0f });
			break;
		case BlockFace::POSITIVE_Y:
			m_vertices[m_vertCnt++] = Vertex({ pos.x + 0.0f,  pos.y + 1.0f,  pos.z + 1.0f }, { 0.0f,  1.0f,  0.0f }, { 0.0f,  0.0f });
			m_vertices[m_vertCnt++] = Vertex({ pos.x + 1.0f,  pos.y + 1.0f,  pos.z + 1.0f }, { 0.0f,  1.0f,  0.0f }, { 0.0f,  1.0f });
			m_vertices[m_vertCnt++] = Vertex({ pos.x + 1.0f,  pos.y + 1.0f,  pos.z + 0.0f }, { 0.0f,  1.0f,  0.0f }, { 1.0f,  1.0f });
			m_vertices[m_vertCnt++] = Vertex({ pos.x + 0.0f,  pos.y + 1.0f,  pos.z + 0.0f }, { 0.0f,  1.0f,  0.0f }, { 1.0f,  0.0f });
			break;
		case BlockFace::NEGATIVE_Y:
			m_vertices[m_vertCnt++] = Vertex({ pos.x + 0.0f,  pos.y + 0.0f,  pos.z + 0.0f }, { 0.0f, -1.0f,  0.0f }, { 0.0f,  0.0f });
			m_vertices[m_vertCnt++] = Vertex({ pos.x + 1.0f,  pos.y + 0.0f,  pos.z + 0.0f }, { 0.0f, -1.0f,  0.0f }, { 0.0f,  1.0f });
			m_vertices[m_vertCnt++] = Vertex({ pos.x + 1.0f,  pos.y + 0.0f,  pos.z + 1.0f }, { 0.0f, -1.0f,  0.0f }, { 1.0f,  1.0f });
			m_vertices[m_vertCnt++] = Vertex({ pos.x + 0.0f,  pos.y + 0.0f,  pos.z + 1.0f }, { 0.0f, -1.0f,  0.0f }, { 1.0f,  0.0f });
			break;

		default: break;

		}

		// increment index count
		m_indexCnt += 6;

	}

} // MK