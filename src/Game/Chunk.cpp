#include <Game/Chunk.hpp>
#include <glad/glad.h>
#include <cstring>

// NB: Just a test. TODO, make an add faces method.

		/*
		// Front
		m_chunk.m_vertexArray[0]  = Vertex({ 0.0f,  0.0f,  1.0f }, { 0.0f,  0.0f,  1.0f }, { 0.0f,  0.0f });
		m_chunk.m_vertexArray[1]  = Vertex({ 1.0f,  0.0f,  1.0f }, { 0.0f,  0.0f,  1.0f }, { 0.0f,  1.0f });
		m_chunk.m_vertexArray[2]  = Vertex({ 1.0f,  1.0f,  1.0f }, { 0.0f,  0.0f,  1.0f }, { 1.0f,  1.0f });
		m_chunk.m_vertexArray[3]  = Vertex({ 0.0f,  1.0f,  1.0f }, { 0.0f,  0.0f,  1.0f }, { 1.0f,  0.0f });

		// Back
		m_chunk.m_vertexArray[4]  = Vertex({ 1.0f,  0.0f,  0.0f }, { 0.0f,  0.0f, -1.0f }, { 0.0f,  0.0f });
		m_chunk.m_vertexArray[5]  = Vertex({ 0.0f,  0.0f,  0.0f }, { 0.0f,  0.0f, -1.0f }, { 0.0f,  1.0f });
		m_chunk.m_vertexArray[6]  = Vertex({ 0.0f,  1.0f,  0.0f }, { 0.0f,  0.0f, -1.0f }, { 1.0f,  1.0f });
		m_chunk.m_vertexArray[7]  = Vertex({ 1.0f,  1.0f,  0.0f }, { 0.0f,  0.0f, -1.0f }, { 1.0f,  0.0f });

		// Left
		m_chunk.m_vertexArray[8]  = Vertex({ 0.0f,  0.0f,  0.0f }, { -1.0f,  0.0f,  0.0f }, { 0.0f,  0.0f });
		m_chunk.m_vertexArray[9]  = Vertex({ 0.0f,  0.0f,  1.0f }, { -1.0f,  0.0f,  0.0f }, { 0.0f,  1.0f });
		m_chunk.m_vertexArray[10] = Vertex({ 0.0f,  1.0f,  1.0f }, { -1.0f,  0.0f,  0.0f }, { 1.0f,  1.0f });
		m_chunk.m_vertexArray[11] = Vertex({ 0.0f,  1.0f,  0.0f }, { -1.0f,  0.0f,  0.0f }, { 1.0f,  0.0f });

		// Right
		m_chunk.m_vertexArray[12] = Vertex({ 1.0f,  0.0f,  1.0f }, { 1.0f,  0.0f,  0.0f }, { 0.0f,  0.0f });
		m_chunk.m_vertexArray[13] = Vertex({ 1.0f,  0.0f,  0.0f }, { 1.0f,  0.0f,  0.0f }, { 0.0f,  1.0f });
		m_chunk.m_vertexArray[14] = Vertex({ 1.0f,  1.0f,  0.0f }, { 1.0f,  0.0f,  0.0f }, { 1.0f,  1.0f });
		m_chunk.m_vertexArray[15] = Vertex({ 1.0f,  1.0f,  1.0f }, { 1.0f,  0.0f,  0.0f }, { 1.0f,  0.0f });

		// Bottom
		m_chunk.m_vertexArray[16] = Vertex({ 0.0f,  0.0f,  0.0f }, { 0.0f, -1.0f,  0.0f }, { 0.0f,  0.0f });
		m_chunk.m_vertexArray[17] = Vertex({ 1.0f,  0.0f,  0.0f }, { 0.0f, -1.0f,  0.0f }, { 0.0f,  1.0f });
		m_chunk.m_vertexArray[18] = Vertex({ 1.0f,  0.0f,  1.0f }, { 0.0f, -1.0f,  0.0f }, { 1.0f,  1.0f });
		m_chunk.m_vertexArray[19] = Vertex({ 0.0f,  0.0f,  1.0f }, { 0.0f, -1.0f,  0.0f }, { 1.0f,  0.0f });

		// Top
		m_chunk.m_vertexArray[20] = Vertex({ 0.0f,  1.0f,  1.0f }, { 0.0f,  1.0f,  0.0f }, { 0.0f,  0.0f });
		m_chunk.m_vertexArray[21] = Vertex({ 1.0f,  1.0f,  1.0f }, { 0.0f,  1.0f,  0.0f }, { 0.0f,  1.0f });
		m_chunk.m_vertexArray[22] = Vertex({ 1.0f,  1.0f,  0.0f }, { 0.0f,  1.0f,  0.0f }, { 1.0f,  1.0f });
		m_chunk.m_vertexArray[23] = Vertex({ 0.0f,  1.0f,  0.0f }, { 0.0f,  1.0f,  0.0f }, { 1.0f,  0.0f });
		*/


// Block Face data

// Vertex data
static MK::Vertex cube_vertices[24] = {

	// Front
	{{ 0.0f,  0.0f,  1.0f },    { 0.0f,  0.0f,  1.0f },    { 0.0f,  0.0f }},
	{{ 1.0f,  0.0f,  1.0f },    { 0.0f,  0.0f,  1.0f },    { 0.0f,  1.0f }},
	{{ 1.0f,  1.0f,  1.0f },    { 0.0f,  0.0f,  1.0f },    { 1.0f,  1.0f }},
	{{ 0.0f,  1.0f,  1.0f },    { 0.0f,  0.0f,  1.0f },    { 1.0f,  0.0f }},

	// Back				  
	{{ 1.0f,  0.0f,  0.0f },    { 0.0f,  0.0f, -1.0f },    { 0.0f,  0.0f }},
	{{ 0.0f,  0.0f,  0.0f },    { 0.0f,  0.0f, -1.0f },    { 0.0f,  1.0f }},
	{{ 0.0f,  1.0f,  0.0f },    { 0.0f,  0.0f, -1.0f },    { 1.0f,  1.0f }},
	{{ 1.0f,  1.0f,  0.0f },    { 0.0f,  0.0f, -1.0f },    { 1.0f,  0.0f }},

	// Left				  
	{{ 0.0f,  0.0f,  0.0f },    {-1.0f,  0.0f,  0.0f },    { 0.0f,  0.0f }},
	{{ 0.0f,  0.0f,  1.0f },    {-1.0f,  0.0f,  0.0f },    { 0.0f,  1.0f }},
	{{ 0.0f,  1.0f,  1.0f },    {-1.0f,  0.0f,  0.0f },    { 1.0f,  1.0f }},
	{{ 0.0f,  1.0f,  0.0f },    {-1.0f,  0.0f,  0.0f },    { 1.0f,  0.0f }},

	// Right			  
	{{ 1.0f,  0.0f,  1.0f },    { 1.0f,  0.0f,  0.0f },    { 0.0f,  0.0f }},
	{{ 1.0f,  0.0f,  0.0f },    { 1.0f,  0.0f,  0.0f },    { 0.0f,  1.0f }},
	{{ 1.0f,  1.0f,  0.0f },    { 1.0f,  0.0f,  0.0f },    { 1.0f,  1.0f }},
	{{ 1.0f,  1.0f,  1.0f },    { 1.0f,  0.0f,  0.0f },    { 1.0f,  0.0f }},

	// Bottom			  
	{{ 0.0f,  0.0f,  0.0f },    { 0.0f, -1.0f,  0.0f },    { 0.0f,  0.0f }},
	{{ 1.0f,  0.0f,  0.0f },    { 0.0f, -1.0f,  0.0f },    { 0.0f,  1.0f }},
	{{ 1.0f,  0.0f,  1.0f },    { 0.0f, -1.0f,  0.0f },    { 1.0f,  1.0f }},
	{{ 0.0f,  0.0f,  1.0f },    { 0.0f, -1.0f,  0.0f },    { 1.0f,  0.0f }},

	// Top				  
	{{ 0.0f,  1.0f,  1.0f },    { 0.0f,  1.0f,  0.0f },    { 0.0f,  0.0f }},
	{{ 1.0f,  1.0f,  1.0f },    { 0.0f,  1.0f,  0.0f },    { 0.0f,  1.0f }},
	{{ 1.0f,  1.0f,  0.0f },    { 0.0f,  1.0f,  0.0f },    { 1.0f,  1.0f }},
	{{ 0.0f,  1.0f,  0.0f },    { 0.0f,  1.0f,  0.0f },    { 1.0f,  0.0f }},
};

// Index data
static u32 cube_indices[36] = {
	0,  1,  2,
	2,  3,  0,

	4,  5,  6,
	6,  7,  4,

	8,  9,  10,
	10, 11, 8,

	12, 13, 14,
	14, 15, 12,

	16, 17, 18,
	18, 19, 16,

	20, 21, 22,
	22, 23, 20,
};


namespace MK {

	// Flattened 3D Access.
	static u32 IndexFrom3D(ivec3 _3DPosition) {
		return _3DPosition.x + (ChuckSize * _3DPosition.y) + (ChuckSize * ChuckSize * _3DPosition.z);
	}

	// Vertex
	Vertex::Vertex(std::array<f32, 3> position, std::array<f32, 3> normal, std::array<f32, 2> uv)
		: position(position), normal(normal), uv(uv) {}
	

	Chunk::Chunk(vec3 p) : m_position(p) {

		m_blocks.fill(BlockType::AIR);
		m_blocks[IndexFrom3D({ 0, 0, 0 })] = BlockType::DIRT;

		std::array<Vertex, 24> m_verts = {};

		m_verts[0] = Vertex({ 0.0f,  0.0f,  1.0f }, { 0.0f,  0.0f,  1.0f }, { 0.0f,  0.0f });
		m_verts[1] = Vertex({ 1.0f,  0.0f,  1.0f }, { 0.0f,  0.0f,  1.0f }, { 0.0f,  1.0f });
		m_verts[2] = Vertex({ 1.0f,  1.0f,  1.0f }, { 0.0f,  0.0f,  1.0f }, { 1.0f,  1.0f });
		m_verts[3] = Vertex({ 0.0f,  1.0f,  1.0f }, { 0.0f,  0.0f,  1.0f }, { 1.0f,  0.0f });

		// Back
		m_verts[4] = Vertex({ 1.0f,  0.0f,  0.0f }, { 0.0f,  0.0f, -1.0f }, { 0.0f,  0.0f });
		m_verts[5] = Vertex({ 0.0f,  0.0f,  0.0f }, { 0.0f,  0.0f, -1.0f }, { 0.0f,  1.0f });
		m_verts[6] = Vertex({ 0.0f,  1.0f,  0.0f }, { 0.0f,  0.0f, -1.0f }, { 1.0f,  1.0f });
		m_verts[7] = Vertex({ 1.0f,  1.0f,  0.0f }, { 0.0f,  0.0f, -1.0f }, { 1.0f,  0.0f });

		// Left
		m_verts[8] = Vertex({ 0.0f,  0.0f,  0.0f }, { -1.0f,  0.0f,  0.0f }, { 0.0f,  0.0f });
		m_verts[9] = Vertex({ 0.0f,  0.0f,  1.0f }, { -1.0f,  0.0f,  0.0f }, { 0.0f,  1.0f });
		m_verts[10] = Vertex({ 0.0f,  1.0f,  1.0f }, { -1.0f,  0.0f,  0.0f }, { 1.0f,  1.0f });
		m_verts[11] = Vertex({ 0.0f,  1.0f,  0.0f }, { -1.0f,  0.0f,  0.0f }, { 1.0f,  0.0f });

		// Right
		m_verts[12] = Vertex({ 1.0f,  0.0f,  1.0f }, { 1.0f,  0.0f,  0.0f }, { 0.0f,  0.0f });
		m_verts[13] = Vertex({ 1.0f,  0.0f,  0.0f }, { 1.0f,  0.0f,  0.0f }, { 0.0f,  1.0f });
		m_verts[14] = Vertex({ 1.0f,  1.0f,  0.0f }, { 1.0f,  0.0f,  0.0f }, { 1.0f,  1.0f });
		m_verts[15] = Vertex({ 1.0f,  1.0f,  1.0f }, { 1.0f,  0.0f,  0.0f }, { 1.0f,  0.0f });

		// Bottom
		m_verts[16] = Vertex({ 0.0f,  0.0f,  0.0f }, { 0.0f, -1.0f,  0.0f }, { 0.0f,  0.0f });
		m_verts[17] = Vertex({ 1.0f,  0.0f,  0.0f }, { 0.0f, -1.0f,  0.0f }, { 0.0f,  1.0f });
		m_verts[18] = Vertex({ 1.0f,  0.0f,  1.0f }, { 0.0f, -1.0f,  0.0f }, { 1.0f,  1.0f });
		m_verts[19] = Vertex({ 0.0f,  0.0f,  1.0f }, { 0.0f, -1.0f,  0.0f }, { 1.0f,  0.0f });

		// Top
		m_verts[20] = Vertex({ 0.0f,  1.0f,  1.0f }, { 0.0f,  1.0f,  0.0f }, { 0.0f,  0.0f });
		m_verts[21] = Vertex({ 1.0f,  1.0f,  1.0f }, { 0.0f,  1.0f,  0.0f }, { 0.0f,  1.0f });
		m_verts[22] = Vertex({ 1.0f,  1.0f,  0.0f }, { 0.0f,  1.0f,  0.0f }, { 1.0f,  1.0f });
		m_verts[23] = Vertex({ 0.0f,  1.0f,  0.0f }, { 0.0f,  1.0f,  0.0f }, { 1.0f,  0.0f });

		vertCnt = 24;
		indexCnt = 36;


		m_vao.bind();

		m_vbo.setData(m_verts.data(), vertCnt * sizeof(Vertex));
		m_vbo.setLayout({
			AttribType::FLOAT3,
			AttribType::FLOAT3,
			AttribType::FLOAT2
			});

		m_ibo.setData(cube_indices, sizeof(cube_indices));

		m_vao.unbind();

	}

	void Chunk::add(ivec3 pos, BlockType block) {

		// bounds check
		if ( 0 <= pos.x && pos.x <= 15 && 0 <= pos.y && pos.y <= 15 && 0 <= pos.z && pos.z <= 15 ) {
			m_blocks[IndexFrom3D(pos)] = BlockType::DIRT;
		}
		else {
			std::cout << "\033[31mFailed to add block, out of bounds!\033[0m\n";
		}
	}
	void Chunk::remove(ivec3 pos) {

		// bounds check
		if (0 <= pos.x && pos.x <= 15 && 0 <= pos.y && pos.y <= 15 && 0 <= pos.z && pos.z <= 15) {
			m_blocks[IndexFrom3D(pos)] = BlockType::AIR;
		}
		else {
			std::cout << "\033[31mFailed to add block, out of bounds!\033[0m\n";
		}
	}

	void Chunk::draw(const mat4& VP, Shader& shader) {

		for (f32 z = 0.0f; z < 16.0f; z += 1.0f) {
			for (f32 y = 0.0f; y < 16.0f; y += 1.0f) {
				for (f32 x = 0.0f; x < 16.0f; x += 1.0f) {

					// Only draw if the Chunk is dirt.
					if (m_blocks[IndexFrom3D(vec3(x, y, z))] == BlockType::DIRT) {
						mat4 model = glm::translate(mat4(1.0f), ((m_position * 16.0f) + vec3(x, y, z)));
						shader.SetMat4("u_M", model);

						m_vao.bind();
						m_ibo.bind();
						glDrawElements(GL_TRIANGLES, indexCnt, GL_UNSIGNED_INT, (const void*)0);
						m_vao.unbind();
					}
				}
			}
		}
	}

	void Chunk::del() {

		m_ibo.del();
		m_vbo.del();
		m_vao.del();
	}

} // MK