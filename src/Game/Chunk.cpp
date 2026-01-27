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
		: position(position), normal(normal), uv(uv) { }


	// Chunk
	Chunk::Chunk(ivec3 chunkPos): chunkPos(chunkPos) {
		// All the blocks in the chunk are gonna be air
		m_blocks.fill(BlockType::AIR);


		// Data

		Vertex vertices[24] = {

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

		u32 indices[36] = {			// [0, 1, 2, 2, 3, 0][ index % 6 ] + quad_index. Thats the formula basically :D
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

		m_chunk.m_vertexCnt = 24;
		m_chunk.m_indexCnt = 36;


		//===== INITIALIZE GL OBJECTS =====
		m_chunk.m_vao.bind();

		m_chunk.m_vbo.setData(vertices, sizeof(vertices));
		m_chunk.m_vbo.setLayout({
			AttribType::FLOAT3,
			AttribType::FLOAT3,
			AttribType::FLOAT2,
		});

		m_chunk.m_ibo.setData(indices, sizeof(indices));

		m_chunk.m_vao.unbind();
	}

	void Chunk::addBlock(ivec3 pos, BlockType block) {
		m_blocks[IndexFrom3D(pos)] = block;
	}
	void Chunk::removeBlock(ivec3 pos) {
		m_blocks[IndexFrom3D(pos)] = BlockType::AIR;
	}
	BlockType Chunk::getBlock(ivec3 pos) {
		return m_blocks[IndexFrom3D(pos)];
	}

	void Chunk::draw(mat4 VP, Shader& shader) {

		shader.bind();
		shader.SetMat4("u_VP", VP);

		m_chunk.m_vao.bind();
		m_chunk.m_ibo.bind();
		glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, (const void*)0);
		m_chunk.m_vao.unbind();
	}

	Block::Block(vec3 p): m_position(p) {

		m_vao.bind();

		m_vbo.setData(cube_vertices, sizeof(cube_vertices));
		m_vbo.setLayout({
			AttribType::FLOAT3,
			AttribType::FLOAT3,
			AttribType::FLOAT2
		});

		m_ibo.setData(cube_indices, sizeof(cube_indices));

		m_vao.unbind();

	}

	void Block::draw(const mat4& VP, Shader& shader) {

		mat4 model = glm::translate(mat4(1.0f), m_position);
		shader.SetMat4("u_M", model);

		m_vao.bind();
		m_ibo.bind();
		glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, (const void*)0);
		m_vao.unbind();
	}

	void Block::del() {

		m_ibo.del();
		m_vbo.del();
		m_vao.del();
	}

} // MK