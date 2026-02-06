#include <Game/Chunk.hpp>
#include <glad/glad.h>
#include <cstring>

#include <assets.hpp>
#include <window.hpp>
#include <input.hpp>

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

		add(0, 0, 0, BlockType::DIRT);
	}

	void Chunk::add(ivec3 pos, BlockType block) {
		if ((0 <= pos.x && pos.x <= 15 && 0 <= pos.y && pos.y <= 15 && 0 <= pos.z && pos.z <= 15) != true) return;
		m_blocks[IndexFrom3D(pos)] = BlockType::DIRT;
		m_dirty = true;
	}
	void Chunk::add(i32 x, i32 y, i32 z, BlockType block) {
		if ((0 <= x && x <= 15 && 0 <= y && y <= 15 && 0 <= z && z <= 15) != true) return;
		m_blocks[IndexFrom3D(x, y, z)] = block;
		m_dirty = true;
	}

	void Chunk::remove(ivec3 pos) {
		if (0 <= pos.x && pos.x <= 15 && 0 <= pos.y && pos.y <= 15 && 0 <= pos.z && pos.z <= 15) {
			m_blocks[IndexFrom3D(pos)] = BlockType::AIR;
		}
	}
	void Chunk::remove(i32 x, i32 y, i32 z) {
		if (0 <= x && x <= 15 && 0 <= y && y <= 15 && 0 <= z && z <= 15) {
			m_blocks[IndexFrom3D(x, y, z)] = BlockType::AIR;
		}
	}

	void Chunk::draw(vec3 viewPos, const mat4& VP, Ref<Shader> shader) {

		// don't do anything if there's nothing to draw.
		if (m_indexCnt == 0) return;

		// move the chunk mesh to it's world-space position.
		vec3 chunkPos = m_position * static_cast<f32>(ChunkSize);
		mat4 model = glm::translate(mat4(1.0f), chunkPos);
		shader->SetMat4("u_M", model);

		// draw chunk mesh.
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
						BlockType CurrentType = m_blocks[IndexFrom3D(x, y, z)];
						if (CurrentType != BlockType::AIR) {

							// emit block faces. TODO: think of a way to get the neighboring chunks, for now the faces between chunks will be filled

							// Z axis
							if (0 <= (x) && (x) <= 15 && 0 <= (y) && (y) <= 15 && 0 <= (z + 1) && (z + 1) <= 15) {
								if (m_blocks[IndexFrom3D(x, y, z + 1)] == BlockType::AIR) emitFace(ivec3(x, y, z), CurrentType, BlockFace::POSITIVE_Z);
							}
							else emitFace(ivec3(x, y, z), CurrentType, BlockFace::POSITIVE_Z);

							if (0 <= (x) && (x) <= 15 && 0 <= (y) && (y) <= 15 && 0 <= (z - 1) && (z - 1) <= 15) {
								if (m_blocks[IndexFrom3D(x, y, z - 1)] == BlockType::AIR) emitFace(ivec3(x, y, z), CurrentType, BlockFace::NEGATIVE_Z);
							}
							else emitFace(ivec3(x, y, z), CurrentType, BlockFace::NEGATIVE_Z);


							// Y axis
							if (0 <= (x) && (x) <= 15 && 0 <= (y + 1) && (y + 1) <= 15 && 0 <= (z) && (z) <= 15) {
								if (m_blocks[IndexFrom3D(x, y + 1, z)] == BlockType::AIR) emitFace(ivec3(x, y, z), CurrentType, BlockFace::POSITIVE_Y);
							}
							else emitFace(ivec3(x, y, z), CurrentType, BlockFace::POSITIVE_Y);

							if (0 <= (x) && (x) <= 15 && 0 <= (y - 1) && (y - 1) <= 15 && 0 <= (z) && (z) <= 15) {
								if (m_blocks[IndexFrom3D(x, y - 1, z)] == BlockType::AIR) emitFace(ivec3(x, y, z), CurrentType, BlockFace::NEGATIVE_Y);
							}
							else emitFace(ivec3(x, y, z), CurrentType, BlockFace::NEGATIVE_Y);


							// X axis
							if (0 <= (x + 1) && (x + 1) <= 15 && 0 <= (y) && (y) <= 15 && 0 <= (z) && (z) <= 15) {
								if (m_blocks[IndexFrom3D(x + 1, y, z)] == BlockType::AIR) emitFace(ivec3(x, y, z), CurrentType, BlockFace::POSITIVE_X);
							}
							else emitFace(ivec3(x, y, z), CurrentType, BlockFace::POSITIVE_X);

							if (0 <= (x - 1) && (x - 1) <= 15 && 0 <= (y) && (y) <= 15 && 0 <= (z) && (z) <= 15) {
								if (m_blocks[IndexFrom3D(x - 1, y, z)] == BlockType::AIR) emitFace(ivec3(x, y, z), CurrentType, BlockFace::NEGATIVE_X);
							}
							else emitFace(ivec3(x, y, z), CurrentType, BlockFace::NEGATIVE_X);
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

	void Chunk::emitFace(ivec3 pos, BlockType type, BlockFace face) {

		// checks
		if ((0 <= pos.x && pos.x <= 15 && 0 <= pos.y && pos.y <= 15 && 0 <= pos.z && pos.z <= 15) != true) return;
		if ((m_vertCnt + 4) >= MaxChunkVertices || (m_indexCnt + 6) >= MaxChunkIndices) return;

		// TODO: Decide on a fixed atlas width
		Ref<Texture> tex = AssetManager::getTexture("terrain_diffuse");
		m_assert((tex != nullptr), "Failed to retrieve the texture with the id 'terrain_diffuse' from the AssetManager!");

		// Get the number of tiles in the Horizontal and Vertical directions
		i32 CntW = static_cast<i32>(tex->width / TileSize);
		i32 CntH = static_cast<i32>(tex->height / TileSize);

		// Get the Tile index using the BlockType and BlockFace. TODO: implement that flag thing for faces that need directions.
		i32 Idx = (static_cast<i32>(type) - 1) * 6 + static_cast<i32>(face);

		// Get the grid position of the image in original texture
		i32 CellX = (Idx % CntW);
		i32 CellY = (static_cast<i32>(Idx / CntW) % CntH);

		// Calculate UV sizes
		f32 TSX = 1.0f / CntW;
		f32 TSY = 1.0f / CntH;

		// Calculate the UV co-ordinates.
		/*
		std::array<f32, 2> uv00 = { (CellX + 0) * TSX, (CellY + 0) * TSY };		// top-left
		std::array<f32, 2> uv01 = { (CellX + 0) * TSX, (CellY + 1) * TSY };		// top-right
		std::array<f32, 2> uv11 = { (CellX + 1) * TSX, (CellY + 1) * TSY };		// bottom-right
		std::array<f32, 2> uv10 = { (CellX + 1) * TSX, (CellY + 0) * TSY };		// bottom-left
		*/

		std::array<f32, 2> uv00 = { (CellX + 0) * TSX, (CellY + 1) * TSY };		// top-left
		std::array<f32, 2> uv01 = { (CellX + 1) * TSX, (CellY + 1) * TSY };		// top-right
		std::array<f32, 2> uv11 = { (CellX + 1) * TSX, (CellY + 0) * TSY };		// bottom-right
		std::array<f32, 2> uv10 = { (CellX + 0) * TSX, (CellY + 0) * TSY };		// bottom-left

		// Push the appropriate face and increment vertex count.
		switch (face) {
		case BlockFace::POSITIVE_Z:
			m_vertices[m_vertCnt++] = Vertex({ pos.x + 0.0f,  pos.y + 0.0f,  pos.z + 1.0f }, { 0.0f,  0.0f,  1.0f }, uv00);
			m_vertices[m_vertCnt++] = Vertex({ pos.x + 1.0f,  pos.y + 0.0f,  pos.z + 1.0f }, { 0.0f,  0.0f,  1.0f }, uv01);
			m_vertices[m_vertCnt++] = Vertex({ pos.x + 1.0f,  pos.y + 1.0f,  pos.z + 1.0f }, { 0.0f,  0.0f,  1.0f }, uv11);
			m_vertices[m_vertCnt++] = Vertex({ pos.x + 0.0f,  pos.y + 1.0f,  pos.z + 1.0f }, { 0.0f,  0.0f,  1.0f }, uv10);
			break;
		case BlockFace::NEGATIVE_Z:
			m_vertices[m_vertCnt++] = Vertex({ pos.x + 1.0f,  pos.y + 0.0f,  pos.z + 0.0f }, { 0.0f,  0.0f, -1.0f }, uv00);
			m_vertices[m_vertCnt++] = Vertex({ pos.x + 0.0f,  pos.y + 0.0f,  pos.z + 0.0f }, { 0.0f,  0.0f, -1.0f }, uv01);
			m_vertices[m_vertCnt++] = Vertex({ pos.x + 0.0f,  pos.y + 1.0f,  pos.z + 0.0f }, { 0.0f,  0.0f, -1.0f }, uv11);
			m_vertices[m_vertCnt++] = Vertex({ pos.x + 1.0f,  pos.y + 1.0f,  pos.z + 0.0f }, { 0.0f,  0.0f, -1.0f }, uv10);
			break;
		case BlockFace::POSITIVE_X:
			m_vertices[m_vertCnt++] = Vertex({ pos.x + 1.0f,  pos.y + 0.0f,  pos.z + 1.0f }, { 1.0f,  0.0f,  0.0f }, uv00);
			m_vertices[m_vertCnt++] = Vertex({ pos.x + 1.0f,  pos.y + 0.0f,  pos.z + 0.0f }, { 1.0f,  0.0f,  0.0f }, uv01);
			m_vertices[m_vertCnt++] = Vertex({ pos.x + 1.0f,  pos.y + 1.0f,  pos.z + 0.0f }, { 1.0f,  0.0f,  0.0f }, uv11);
			m_vertices[m_vertCnt++] = Vertex({ pos.x + 1.0f,  pos.y + 1.0f,  pos.z + 1.0f }, { 1.0f,  0.0f,  0.0f }, uv10);
			break;
		case BlockFace::NEGATIVE_X:
			m_vertices[m_vertCnt++] = Vertex({ pos.x + 0.0f,  pos.y + 0.0f,  pos.z + 0.0f }, { -1.0f,  0.0f, 0.0f }, uv00);
			m_vertices[m_vertCnt++] = Vertex({ pos.x + 0.0f,  pos.y + 0.0f,  pos.z + 1.0f }, { -1.0f,  0.0f, 0.0f }, uv01);
			m_vertices[m_vertCnt++] = Vertex({ pos.x + 0.0f,  pos.y + 1.0f,  pos.z + 1.0f }, { -1.0f,  0.0f, 0.0f }, uv11);
			m_vertices[m_vertCnt++] = Vertex({ pos.x + 0.0f,  pos.y + 1.0f,  pos.z + 0.0f }, { -1.0f,  0.0f, 0.0f }, uv10);
			break;
		case BlockFace::POSITIVE_Y:
			m_vertices[m_vertCnt++] = Vertex({ pos.x + 0.0f,  pos.y + 1.0f,  pos.z + 1.0f }, { 0.0f,  1.0f,  0.0f }, uv00);
			m_vertices[m_vertCnt++] = Vertex({ pos.x + 1.0f,  pos.y + 1.0f,  pos.z + 1.0f }, { 0.0f,  1.0f,  0.0f }, uv01);
			m_vertices[m_vertCnt++] = Vertex({ pos.x + 1.0f,  pos.y + 1.0f,  pos.z + 0.0f }, { 0.0f,  1.0f,  0.0f }, uv11);
			m_vertices[m_vertCnt++] = Vertex({ pos.x + 0.0f,  pos.y + 1.0f,  pos.z + 0.0f }, { 0.0f,  1.0f,  0.0f }, uv10);
			break;
		case BlockFace::NEGATIVE_Y:
			m_vertices[m_vertCnt++] = Vertex({ pos.x + 0.0f,  pos.y + 0.0f,  pos.z + 0.0f }, { 0.0f, -1.0f,  0.0f }, uv00);
			m_vertices[m_vertCnt++] = Vertex({ pos.x + 1.0f,  pos.y + 0.0f,  pos.z + 0.0f }, { 0.0f, -1.0f,  0.0f }, uv01);
			m_vertices[m_vertCnt++] = Vertex({ pos.x + 1.0f,  pos.y + 0.0f,  pos.z + 1.0f }, { 0.0f, -1.0f,  0.0f }, uv11);
			m_vertices[m_vertCnt++] = Vertex({ pos.x + 0.0f,  pos.y + 0.0f,  pos.z + 1.0f }, { 0.0f, -1.0f,  0.0f }, uv10);
			break;

		default: break;

		}

		// increment index count
		m_indexCnt += 6;

	}



	// Terrain
	void Terrain::init() {

	}

	void Terrain::add(f32 x, f32 y, f32 z, BlockType type) {

		// calculate chunk position.
		i32 cX = std::floor(x / 16);
		i32 cY = std::floor(y / 16);
		i32 cZ = std::floor(z / 16);

		// check if the chunk exists or not.
		u64 HashKey = hashVec3(cX, cY, cZ);
		if (m_chunks.find(HashKey) == m_chunks.end()) return;

		// calculate the block position within the chunk.
		i32 bX = std::floor(x) - (cX * ChunkSize);
		i32 bY = std::floor(y) - (cY * ChunkSize);
		i32 bZ = std::floor(z) - (cZ * ChunkSize);

		// add the block to the chunk (NB: at this point, we've already confirmed that the chunk exists)
		Chunk& chk = m_chunks.at(HashKey);
		chk.add(bX, bY, bZ, type);

	}
	void Terrain::remove(f32 x, f32 y, f32 z, BlockType type) {

		// calculate chunk position.
		i32 cX = std::floor(x / 16);
		i32 cY = std::floor(y / 16);
		i32 cZ = std::floor(z / 16);

		// check if the chunk exists or not.
		i64 HashKey = hashVec3(cX, cY, cZ);
		if (m_chunks.find(HashKey) == m_chunks.end()) return;

		// calculate the block position within the chunk.
		i32 bX = std::floor(x) - (cX * ChunkSize);
		i32 bY = std::floor(y) - (cY * ChunkSize);
		i32 bZ = std::floor(z) - (cZ * ChunkSize);

		// add the block to the chunk (NB: at this point, we've already confirmed that the chunk exists)
		Chunk& chk = m_chunks.at(HashKey);
		chk.remove(bX, bY, bZ);

	}
	void Terrain::draw(vec3 viewPos, const mat4& VP) {

		// get the shader
		Ref<Shader> shader = AssetManager::getShader("phong shader");
		m_assert((shader != nullptr), "'phong shader' is not in the AssetManager");
		shader->bind();
		shader->SetMat4("u_VP", VP);

		// get the textures
		Ref<Texture> tex0 = AssetManager::getTexture("terrain_diffuse");
		m_assert((tex0 != nullptr), "'terrain_diffuse' is not in the AssetManager");
		shader->SetTexture("u_diffuse", tex0->id, 0);

		// Draw all the chunk meshes. TODO: implement some kind of frustum culling thingy.
		for (auto& [_, chunk] : m_chunks) {

			// draw the chunk mesh
			chunk.draw(viewPos, VP, shader);

			// reconstruct if necessary. TODO: implement a chunk reconstruction delay thingy.
			if (chunk.dirty()) chunk.reconstruct();
		}
	}
	void Terrain::update(vec3 playerPos) {

		// get chunk position
		i32 cX = std::floor(playerPos.x / 16);
		i32 cY = std::floor(playerPos.y / 16);
		i32 cZ = std::floor(playerPos.z / 16);

		// load nearby chunks
		for (i32 z = -renderDist; z <= renderDist; z++) {
			for (i32 y = -renderDist; y <= renderDist; y++) {
				for (i32 x = -renderDist; x <= renderDist; x++) {

					// compute new chunk position
					ivec3 chunkPos = { cX + x, cY + y, cZ + z };

					// create new chunk if it isn't loaded already
					i64 hash = hashVec3(chunkPos.x, chunkPos.y, chunkPos.z);

					if (m_chunks.find(hash) == m_chunks.end()) {

						// check if the chunk was ever saved.
						str filePath = "C:/Users/ncube/Other_projects/MineKraft/maps/000/" + std::to_string(x) +  "_" + std::to_string(y) + "_" + std::to_string(z) + ".bin";

						// attempt to load from disk.
						m_chunks[hash] = Chunk({ x, y, z });
						loadChunk(filePath, m_chunks[hash]);
					}
				}
			}
		}

		// save chunks
		if (Input::IsKeyPressed(KEY_LEFT_CTRL) && Input::IsKeyJustPressed(KEY_S)) {
			for (auto& [_, v] : m_chunks) {

				// get the stuff
				ivec3 pos = ivec3(v.m_position);
				str filePath = "C:/Users/ncube/Other_projects/MineKraft/maps/000/" + std::to_string(pos.x) + "_" + std::to_string(pos.y) + "_" + std::to_string(pos.z) + ".bin";
				saveChunk(filePath, v);
			}
		}
	}


	ivec3 Terrain::getChunkPos(f32 x, f32 y, f32 z) {
		return ivec3(std::floor(x / ChunkSize), std::floor(y / ChunkSize), std::floor(z / ChunkSize));
	}
	bool Terrain::isInDisk(i32 x, i32 y, i32 z) {

		// The folder all the chunks are in
		std::stringstream ss;
		ss << "C:/Users/ncube/Other_projects/MineKraft/maps/000/" << x << "_" << y << "_" << z << ".bin";

		// return 
		return std::filesystem::exists(ss.str());
	}


	bool Terrain::loadChunk(str filePath, Chunk& chunk) {
		std::ifstream in(filePath, std::ios::binary);
		if (!in) {
			std::cout << "Failed to open file for loading chunk!";
			chunk.m_blocks.fill(BlockType::AIR);
			return false;
		}

		// retrieve save data.
		ChunkSave data;
		in.read((char*)(&data), sizeof(data));

		// populate chunk
		chunk.m_vertCnt = data.vertCnt;
		chunk.m_indexCnt = data.indexCnt;
		memcpy(chunk.m_blocks.data(), data.blocks.data(), sizeof(chunk.m_blocks[0]) * chunk.m_blocks.size());

		// close and return
		in.close();
		return true;
	}
	bool Terrain::saveChunk(str filePath, Chunk& chunk) {
		std::ofstream out(filePath, std::ios::binary);
		if (!out) {
			std::cout << "Failed to open file for saving chunk!";
			return false;
		}

		// populate save struct
		ChunkSave data;
		data.vertCnt = chunk.m_vertCnt;
		data.indexCnt = chunk.m_indexCnt;
		memcpy(data.blocks.data(), chunk.m_blocks.data(), sizeof(chunk.m_blocks[0]) * chunk.m_blocks.size());

		// write to file
		out.write((const char*)(&data), sizeof(data));

		// close file and return.
		out.close();
		return true;
	}

} // MK