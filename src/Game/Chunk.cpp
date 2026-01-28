#include <Game/Chunk.hpp>
#include <glad/glad.h>
#include <cstring>

namespace MK {

	// Flattened 3D Access.
	static u32 IndexFrom3D(ivec3 _3DPosition) {
		return _3DPosition.x + (ChuckSize * _3DPosition.y) + (ChuckSize * ChuckSize * _3DPosition.z);
	}

	// Vertex
	Vertex::Vertex(std::array<f32, 3> position, std::array<f32, 3> normal, std::array<f32, 2> uv) : position(position), normal(normal), uv(uv) {}


	Chunk::Chunk(vec3 p) : m_position(p) {

		m_blocks.fill(BlockType::AIR);
		m_blocks[IndexFrom3D({ 0, 0, 0 })] = BlockType::DIRT;

		// emit cube, NB: this 
		emitFace(ivec3(0), BlockFace::POSITIVE_Z);
		emitFace(ivec3(0), BlockFace::NEGATIVE_Z);
		emitFace(ivec3(0), BlockFace::POSITIVE_Y);
		emitFace(ivec3(0), BlockFace::NEGATIVE_Y);
		emitFace(ivec3(0), BlockFace::POSITIVE_X);
		emitFace(ivec3(0), BlockFace::NEGATIVE_X);

		std::cout << "quad count   : " << m_quadCnt << std::endl;
		std::cout << "vertex count : " << m_vertCnt << std::endl;
		std::cout << "index count  : " << m_indexCnt << std::endl;

		m_vao.bind();

		m_vbo.setData(m_vertices.data(), m_vertCnt * sizeof(Vertex));
		m_vbo.setLayout({
			AttribType::FLOAT3,			// Position
			AttribType::FLOAT3,			// Normal
			AttribType::FLOAT2			// UV
			});

		m_ibo.setData(m_indices.data(), m_indexCnt * sizeof(u32));

		m_vao.unbind();

		m_tex = createTexture(2, 2, 4);
		u8 texData[2 * 2 * 4] = {
			0xff, 0x00, 0x00, 0xff,
			0x00, 0xff, 0x00, 0xff,
			0x00, 0x00, 0xff, 0xff,
			0xff, 0xff, 0xff, 0xff,
		};
		setTextureData(m_tex, texData);

	}

	void Chunk::add(ivec3 pos, BlockType block) {

		// bounds check
		if (0 <= pos.x && pos.x <= 15 && 0 <= pos.y && pos.y <= 15 && 0 <= pos.z && pos.z <= 15) {
			m_blocks[IndexFrom3D(pos)] = BlockType::DIRT;
		}
	}
	void Chunk::remove(ivec3 pos) {

		// bounds check
		if (0 <= pos.x && pos.x <= 15 && 0 <= pos.y && pos.y <= 15 && 0 <= pos.z && pos.z <= 15) {
			m_blocks[IndexFrom3D(pos)] = BlockType::AIR;
		}
	}

	void Chunk::draw(vec3 viewPos, const mat4& VP, Shader& shader) {

		mat4 model = glm::translate(mat4(1.0f), (m_position * 16.0f));
		shader.SetMat4("u_M", model);
		shader.SetTexture("u_tex", m_tex->id, 0);
		shader.SetVec3("u_ViewPos", viewPos);

		m_vao.bind();
		m_ibo.bind();
		glDrawElements(GL_TRIANGLES, m_indexCnt, GL_UNSIGNED_INT, (const void*)0);
		m_vao.unbind();
	}

	void Chunk::del() {

		m_ibo.del();
		m_vbo.del();
		m_vao.del();

		freeTexture(m_tex);
	}


	void Chunk::emitFace(ivec3 pos, BlockFace face) {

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

		// Push indices and increment index count

		// triangle 1
		m_indices[m_indexCnt++] = (m_quadCnt * 4) + 0;
		m_indices[m_indexCnt++] = (m_quadCnt * 4) + 1;
		m_indices[m_indexCnt++] = (m_quadCnt * 4) + 2;

		// triangle 2
		m_indices[m_indexCnt++] = (m_quadCnt * 4) + 2;
		m_indices[m_indexCnt++] = (m_quadCnt * 4) + 3;
		m_indices[m_indexCnt++] = (m_quadCnt * 4) + 0;

		m_quadCnt++;

		return;
	}

} // MK