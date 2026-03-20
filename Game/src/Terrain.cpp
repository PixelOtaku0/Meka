#include <Terrain.hpp>
#include <glad/glad.h>
#include <cstring>
#include <assets.hpp>

namespace MK {

	static std::array<u32, MaxChunkIndices> chunkIndices = {};
	static bool chunkIndicesInitialized = false;

	// Flattened 3D Access.
	static inline u32 IndexFrom3D(ivec3 _3DPosition) {
		return _3DPosition.x + (ChunkSize * _3DPosition.y) + (ChunkSize * ChunkSize * _3DPosition.z);
	}
	static inline u32 IndexFrom3D(i32 x, i32 y, i32 z) {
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
	}

	void Chunk::add(ivec3 pos, BlockType block) {
		if ((0 <= pos.x && pos.x <= 15 && 0 <= pos.y && pos.y <= 15 && 0 <= pos.z && pos.z <= 15) != true) return;
		m_blocks[IndexFrom3D(pos)] = block;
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

	void Chunk::del() {
		m_ibo.del();
		m_vbo.del();
		m_vao.del();
	}


	void Chunk::reconstruct(Terrain& world) {

		// reset everything.
		m_vertCnt = m_indexCnt = 0;

		// get diffuse texture handle
		AssetHandle handle = AssetManager::getHandle("TerrainDiffuseTexture");

		// go through every block in the world (adjacent to the current chunk).
		for (i32 z = 0; z < ChunkSize; z++) {
			for (i32 y = 0; y < ChunkSize; y++) {
				for (i32 x = 0; x < ChunkSize; x++) {

					// Get the current block type
					BlockType blockType = m_blocks[IndexFrom3D(x, y, z)];

					// exit early if the current block is air
					if (blockType == BlockType::AIR) continue;

					// check the 6 neighbors and add the corresponing face if necessary.
					for (i32 i = 0; i < 6; i++) {
						ivec3 testBlockPos = ivec3(x, y, z) + FaceDir[i];

						// check if the test block is within the chunk (faster) else check it from the neighboring chunk.
						if (0 <= (testBlockPos.x) && (testBlockPos.x) <= 15 && 0 <= (testBlockPos.y) && (testBlockPos.y) <= 15 && 0 <= (testBlockPos.z) && (testBlockPos.z) <= 15) {
							if (m_blocks[IndexFrom3D(testBlockPos)] == BlockType::AIR) emitFace(ivec3(x, y, z), blockType, (Face)i, handle);
						}
						else {
							if (world.getBlock(testBlockPos.x, testBlockPos.y, testBlockPos.z) == BlockType::AIR) emitFace(ivec3(x, y, z), blockType, (Face)i, handle);
						}
					}
				}
			}
		}

		// upload the vertices to the dynamic vertex buffer.
		m_vao.bind();
		m_vbo.updData(m_vertCnt * sizeof(Vertex), m_vertices.data());
		m_vao.unbind();
	}

	void Chunk::emitFace(ivec3 pos, BlockType type, Face face, AssetHandle handle) {

		// checks
		if ((0 <= pos.x && pos.x <= 15 && 0 <= pos.y && pos.y <= 15 && 0 <= pos.z && pos.z <= 15) != true) return;
		if ((m_vertCnt + 4) >= MaxChunkVertices || (m_indexCnt + 6) >= MaxChunkIndices) return;

		// TODO: Decide on a fixed atlas width
		Ref<Texture> tex = AssetManager::getTexture(handle);

		// Get the number of tiles in the Horizontal and Vertical directions
		i32 Cnt = static_cast<i32>(terrainTextureSize / TileSize);

		// Get the Tile index using the BlockType and BlockFace. TODO: implement that flag thing for faces that need directions.
		i32 Idx = (static_cast<i32>(type) - 1) * 6 + static_cast<i32>(face);

		// Get the grid position of the image in original texture
		i32 CellX = (Idx % Cnt);
		i32 CellY = (static_cast<i32>(Idx / Cnt) % Cnt);

		// Calculate UV sizes
		f32 TS = 1.0f / Cnt;

		// Calculate the UV co-ordinates.
		/*
		std::array<f32, 2> uv00 = { (CellX + 0) * TSX, (CellY + 0) * TSY };		// top-left
		std::array<f32, 2> uv01 = { (CellX + 0) * TSX, (CellY + 1) * TSY };		// top-right
		std::array<f32, 2> uv11 = { (CellX + 1) * TSX, (CellY + 1) * TSY };		// bottom-right
		std::array<f32, 2> uv10 = { (CellX + 1) * TSX, (CellY + 0) * TSY };		// bottom-left
		*/

		std::array<f32, 2> uv00 = { (CellX + 0) * TS, (CellY + 1) * TS };		// top-left
		std::array<f32, 2> uv01 = { (CellX + 1) * TS, (CellY + 1) * TS };		// top-right
		std::array<f32, 2> uv11 = { (CellX + 1) * TS, (CellY + 0) * TS };		// bottom-right
		std::array<f32, 2> uv10 = { (CellX + 0) * TS, (CellY + 0) * TS };		// bottom-left

		// Push the appropriate face and increment vertex count.
		switch (face) {
		case Face::POSITIVE_Z:
			m_vertices[m_vertCnt++] = Vertex({ pos.x + 0.0f,  pos.y + 0.0f,  pos.z + 1.0f }, { 0.0f,  0.0f,  1.0f }, uv00);
			m_vertices[m_vertCnt++] = Vertex({ pos.x + 1.0f,  pos.y + 0.0f,  pos.z + 1.0f }, { 0.0f,  0.0f,  1.0f }, uv01);
			m_vertices[m_vertCnt++] = Vertex({ pos.x + 1.0f,  pos.y + 1.0f,  pos.z + 1.0f }, { 0.0f,  0.0f,  1.0f }, uv11);
			m_vertices[m_vertCnt++] = Vertex({ pos.x + 0.0f,  pos.y + 1.0f,  pos.z + 1.0f }, { 0.0f,  0.0f,  1.0f }, uv10);
			break;
		case Face::NEGATIVE_Z:
			m_vertices[m_vertCnt++] = Vertex({ pos.x + 1.0f,  pos.y + 0.0f,  pos.z + 0.0f }, { 0.0f,  0.0f, -1.0f }, uv00);
			m_vertices[m_vertCnt++] = Vertex({ pos.x + 0.0f,  pos.y + 0.0f,  pos.z + 0.0f }, { 0.0f,  0.0f, -1.0f }, uv01);
			m_vertices[m_vertCnt++] = Vertex({ pos.x + 0.0f,  pos.y + 1.0f,  pos.z + 0.0f }, { 0.0f,  0.0f, -1.0f }, uv11);
			m_vertices[m_vertCnt++] = Vertex({ pos.x + 1.0f,  pos.y + 1.0f,  pos.z + 0.0f }, { 0.0f,  0.0f, -1.0f }, uv10);
			break;
		case Face::POSITIVE_X:
			m_vertices[m_vertCnt++] = Vertex({ pos.x + 1.0f,  pos.y + 0.0f,  pos.z + 1.0f }, { 1.0f,  0.0f,  0.0f }, uv00);
			m_vertices[m_vertCnt++] = Vertex({ pos.x + 1.0f,  pos.y + 0.0f,  pos.z + 0.0f }, { 1.0f,  0.0f,  0.0f }, uv01);
			m_vertices[m_vertCnt++] = Vertex({ pos.x + 1.0f,  pos.y + 1.0f,  pos.z + 0.0f }, { 1.0f,  0.0f,  0.0f }, uv11);
			m_vertices[m_vertCnt++] = Vertex({ pos.x + 1.0f,  pos.y + 1.0f,  pos.z + 1.0f }, { 1.0f,  0.0f,  0.0f }, uv10);
			break;
		case Face::NEGATIVE_X:
			m_vertices[m_vertCnt++] = Vertex({ pos.x + 0.0f,  pos.y + 0.0f,  pos.z + 0.0f }, { -1.0f,  0.0f, 0.0f }, uv00);
			m_vertices[m_vertCnt++] = Vertex({ pos.x + 0.0f,  pos.y + 0.0f,  pos.z + 1.0f }, { -1.0f,  0.0f, 0.0f }, uv01);
			m_vertices[m_vertCnt++] = Vertex({ pos.x + 0.0f,  pos.y + 1.0f,  pos.z + 1.0f }, { -1.0f,  0.0f, 0.0f }, uv11);
			m_vertices[m_vertCnt++] = Vertex({ pos.x + 0.0f,  pos.y + 1.0f,  pos.z + 0.0f }, { -1.0f,  0.0f, 0.0f }, uv10);
			break;
		case Face::POSITIVE_Y:
			m_vertices[m_vertCnt++] = Vertex({ pos.x + 0.0f,  pos.y + 1.0f,  pos.z + 1.0f }, { 0.0f,  1.0f,  0.0f }, uv00);
			m_vertices[m_vertCnt++] = Vertex({ pos.x + 1.0f,  pos.y + 1.0f,  pos.z + 1.0f }, { 0.0f,  1.0f,  0.0f }, uv01);
			m_vertices[m_vertCnt++] = Vertex({ pos.x + 1.0f,  pos.y + 1.0f,  pos.z + 0.0f }, { 0.0f,  1.0f,  0.0f }, uv11);
			m_vertices[m_vertCnt++] = Vertex({ pos.x + 0.0f,  pos.y + 1.0f,  pos.z + 0.0f }, { 0.0f,  1.0f,  0.0f }, uv10);
			break;
		case Face::NEGATIVE_Y:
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
	Terrain::Terrain() {

		// Load Textures
		TextureSettings textureSettings = {};
		textureSettings.MIN_FILTER = TextureMinFilter::NEAREST;
		textureSettings.MAG_FILTER = TextureMagFilter::NEAREST;

		TextureLoadConfig textureLoadConfig = {};
		textureLoadConfig.imagePath = "assets/images/diffuse.png";

		TerrainDiffuseTexture = AssetManager::loadTexture("TerrainDiffuseTexture", textureLoadConfig, textureSettings);

		ivec2 size = AssetManager::getTexture(TerrainDiffuseTexture)->getSize();
		std::stringstream ss;
		ss << " The terrain texture 'assets/images/diffuse.png' must strictly have a size of '" << terrainTextureSize << "x" << terrainTextureSize << "'";
		str err = ss.str();
		m_assert( (size.x == terrainTextureSize && size.y == terrainTextureSize), err);


		// Make Terrain Shader
		ShaderCreateConfig shaderCreateConfig = {};

		shaderCreateConfig.vertSrc = R"(
			#version 430 core

			layout (location = 0) in vec3 aPos;
			layout (location = 1) in vec3 aNorm;
			layout (location = 2) in vec2 aUV;

			layout (location = 0) out vec3 normal;
			layout (location = 1) out vec2 uv;

			uniform	mat4 u_VP;
			uniform	mat4 u_M;

			void main() {
				gl_Position = u_VP * u_M * vec4(aPos, 1.0);
				normal = aNorm;
				uv = aUV;
			}
		)";

		shaderCreateConfig.fragSrc = R"(
			#version 430 core
	
			layout (location = 0) in vec3 normal;
			layout (location = 1) in vec2 uv;

			layout (location = 0) out vec4 fragCol;

			uniform sampler2D u_diffuse;

			void main() {
				fragCol = vec4(texture(u_diffuse, uv).rgb, 1.0);
			}
		)";
		TerrainShader = AssetManager::makeShader("TerrainShader", shaderCreateConfig);

	}
	Terrain::~Terrain() {
		for (auto& [k, v] : m_chunks) {
			v.del();
		}
	}


	BlockType Terrain::getBlock(f32 x, f32 y, f32 z) {

		// calculate chunk position.
		i32 cX = static_cast<i32>(std::floor(x / 16.0f));
		i32 cY = static_cast<i32>(std::floor(y / 16.0f));
		i32 cZ = static_cast<i32>(std::floor(z / 16.0f));

		// check if the chunk exists or not.
		u64 HashKey = hashVec3(cX, cY, cZ);
		if (m_chunks.find(HashKey) == m_chunks.end()) return BlockType::AIR;

		// calculate the block position within the chunk.
		i32 bX = static_cast<i32>(std::floor(x)) % ChunkSize;
		i32 bY = static_cast<i32>(std::floor(y)) % ChunkSize;
		i32 bZ = static_cast<i32>(std::floor(z)) % ChunkSize;

		// return the block type that was found
		return m_chunks[HashKey].m_blocks[IndexFrom3D(bX, bY, bZ)];
	}
	Terrain::HitTestResult Terrain::traverseGrid(vec3 ro, vec3 rd, f32 maxDist) {

		// step size along 1 unit axis.
		vec3 rUnitStepSize = {
			(rd.x == 0.0) ? 1e30f : fabs(1.0f / rd.x),
			(rd.y == 0.0) ? 1e30f : fabs(1.0f / rd.y),
			(rd.z == 0.0) ? 1e30f : fabs(1.0f / rd.z),
		};

		// truncated voxel position.
		ivec3 blockPos = {
			static_cast<i32>(std::floor(ro.x)),
			static_cast<i32>(std::floor(ro.y)),
			static_cast<i32>(std::floor(ro.z))
		};

		vec3 rLength = vec3(0.0f);			// lengths of the 3 vectors stored as a vec3.
		ivec3 rStep = ivec3(0);				// the 3 step directions stored as an ivec3.

		// starting conditions.
		if (rd.x < 0.0f) {
			rStep.x = -1;
			rLength.x = (ro.x - (f32)blockPos.x) * rUnitStepSize.x;
		}
		else {
			rStep.x = 1;
			rLength.x = ((f32)blockPos.x + 1 - ro.x) * rUnitStepSize.x;
		}

		if (rd.y < 0.0f) {
			rStep.y = -1;
			rLength.y = (ro.y - (f32)blockPos.y) * rUnitStepSize.y;
		}
		else {
			rStep.y = 1;
			rLength.y = ((f32)blockPos.y + 1 - ro.y) * rUnitStepSize.y;
		}

		if (rd.z < 0.0f) {
			rStep.z = -1;
			rLength.z = (ro.z - (f32)blockPos.z) * rUnitStepSize.z;
		}
		else {
			rStep.z = 1;
			rLength.z = ((f32)blockPos.z + 1 - ro.z) * rUnitStepSize.z;
		}

		// loop
		Face axis = Face::NEGATIVE_Z;
		bool hit = false;
		f32 dist = 0.0f;

		while (dist < maxDist) {

			// check if the current voxel is air, if not break.
			if (getBlock(blockPos.x, blockPos.y, blockPos.z) != BlockType::AIR) {
				hit = true;
				break;
			}

			// step in the direction with the smallest length.
			if (rLength.x < rLength.y && rLength.x < rLength.z) {
				dist = rLength.x;
				blockPos.x += rStep.x;
				rLength.x += rUnitStepSize.x;

				axis = (rStep.x > 0) ? Face::NEGATIVE_X : Face::POSITIVE_X;
			}
			else if (rLength.y < rLength.z) {
				dist = rLength.y;
				blockPos.y += rStep.y;
				rLength.y += rUnitStepSize.y;

				axis = (rStep.y > 0) ? Face::NEGATIVE_Y : Face::POSITIVE_Y;
			}
			else {
				dist = rLength.z;
				blockPos.z += rStep.z;
				rLength.z += rUnitStepSize.z;

				axis = (rStep.z > 0) ? Face::NEGATIVE_Z : Face::POSITIVE_Z;
			}
		}

		// compile hit test data and return.
		Terrain::HitTestResult result = {
			hit,
			dist,
			blockPos,
			FaceDir[axis],
			ro + rd * dist
		};

		return result;
	}

	void Terrain::add(f32 x, f32 y, f32 z, BlockType type) {

		// calculate chunk position.
		i32 cX = static_cast<i32>(std::floor(x / 16.0f));
		i32 cY = static_cast<i32>(std::floor(y / 16.0f));
		i32 cZ = static_cast<i32>(std::floor(z / 16.0f));

		// check if the chunk exists or not.
		u64 HashKey = hashVec3(cX, cY, cZ);
		if (m_chunks.find(HashKey) == m_chunks.end()) return;

		// calculate the block position within the chunk.
		i32 bX = static_cast<i32>(std::floor(x)) % ChunkSize;
		i32 bY = static_cast<i32>(std::floor(y)) % ChunkSize;
		i32 bZ = static_cast<i32>(std::floor(z)) % ChunkSize;

		// add the block to the chunk (NB: at this point, we've already confirmed that the chunk exists)
		Chunk& chk = m_chunks.at(HashKey);
		chk.add(bX, bY, bZ, type);

	}
	void Terrain::remove(f32 x, f32 y, f32 z, BlockType type) {

		// calculate chunk position.
		i32 cX = static_cast<i32>(std::floor(x / 16.0f));
		i32 cY = static_cast<i32>(std::floor(y / 16.0f));
		i32 cZ = static_cast<i32>(std::floor(z / 16.0f));

		// check if the chunk exists or not.
		u64 HashKey = hashVec3(cX, cY, cZ);
		if (m_chunks.find(HashKey) == m_chunks.end()) return;

		// calculate the block position within the chunk.
		i32 bX = static_cast<i32>(std::floor(x)) % ChunkSize;
		i32 bY = static_cast<i32>(std::floor(y)) % ChunkSize;
		i32 bZ = static_cast<i32>(std::floor(z)) % ChunkSize;

		// add the block to the chunk (NB: at this point, we've already confirmed that the chunk exists)
		Chunk& chk = m_chunks.at(HashKey);
		chk.remove(bX, bY, bZ);

	}
	void Terrain::draw(vec3 viewPos, const mat4& VP) {

		// get the shader
		Ref<Shader> shader = AssetManager::getShader(TerrainShader);
		shader->bind();
		shader->SetMat4("u_VP", VP);

		// get the textures
		Ref<Texture> tex0 = AssetManager::getTexture(TerrainDiffuseTexture);
		shader->SetTexture("u_diffuse", tex0->getID(), 0);

		// Draw all the chunk meshes. TODO: implement some kind of frustum culling thingy.
		for (auto& [_, chunk] : m_chunks) {
			chunk.draw(viewPos, VP, shader);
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

					// Check if the chunk falls within the sphere of radius 'renderDist'
					if (x * x + y * y + z * z < renderDist * renderDist) {

						// get the target chunk's hash in the chunk map.
						ivec3 chunkPos = { cX + x, cY + y, cZ + z };
						u64 hash = hashVec3(chunkPos.x, chunkPos.y, chunkPos.z);

						// If the chunk is not found in the map, construct a new chunk.

						auto it = m_chunks.find(hash);
						if (it == m_chunks.end()) {
							m_chunks.emplace(hash, Chunk(chunkPos));
						}
					}
				}
			}
		}

		// remesh chunks
		for (auto& [hash, chunk] : m_chunks) {

			// If a chunk is dirty.
			if (chunk.m_dirty && !chunk.m_inDirtyQueue) {

				// Add to dirty queue.
				chunk.m_inDirtyQueue = true;
				m_dirtyChunks.push(hash);
			}
			chunk.m_dirty = false;

			// if the chunks are out of range, add to unload queue.
			bool in_range =
				std::clamp((i64)chunk.m_position.x, cX - renderDist, cX + renderDist) == (i64)chunk.m_position.x &&
				std::clamp((i64)chunk.m_position.y, cY - renderDist, cY + renderDist) == (i64)chunk.m_position.y &&
				std::clamp((i64)chunk.m_position.z, cZ - renderDist, cZ + renderDist) == (i64)chunk.m_position.z;

			if (!in_range && !chunk.m_inUnloadQueue) {

				// Add to unload queue
				chunk.m_inUnloadQueue = true;
				m_unloadChunks.push(hash);
			}
		}

		// remesh chunks
		if (!m_dirtyChunks.empty()) {

			// pop chunk hash from dirty queue
			u64 hash = m_dirtyChunks.front();
			m_dirtyChunks.pop();

			// check for the chunk in the chunk map
			if (m_chunks.find(hash) != m_chunks.end()) {
				Chunk& chunk = m_chunks[hash];
				chunk.reconstruct(*this);
				chunk.m_inDirtyQueue = false;
			}
		}

		// load chunks
		if (!m_unloadChunks.empty()) {

			// pop chunk hash from unload queue
			u64 hash = m_unloadChunks.front();
			m_unloadChunks.pop();

			// check if the chunk is in the chunk map
			if (m_chunks.find(hash) != m_chunks.end()) {
				Chunk& chunk = m_chunks[hash];

				// TODO: Implement saving to binary file.

				chunk.del();
				m_chunks.erase(hash);
			}
		}
	}


	ivec3 Terrain::getChunkPos(f32 x, f32 y, f32 z) {
		return ivec3(std::floor(x / ChunkSize), std::floor(y / ChunkSize), std::floor(z / ChunkSize));
	}
	i32 Terrain::getChunkCnt() {
		return m_chunks.size();
	}
	bool Terrain::isInDisk(i32 x, i32 y, i32 z) {

		// The folder all the chunks are in
		std::stringstream ss;
		ss << "maps/000/" << x << "_" << y << "_" << z << ".bin";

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