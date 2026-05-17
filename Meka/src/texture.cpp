#include <texture.hpp>

#define STB_IMAGE_IMPLEMENTATION
#include <stb_image/stb_image.h>


namespace MK {

#pragma region LoadPixelData

	std::vector<u8> LoadPixelData(str imagePath, i32& width, i32& height, i32& nrChannels) {

		// flip horizontally. TODO: figure out why this is causing problems
		// stbi_set_flip_vertically_on_load(true);

		// load data from disk.
		u8* raw_data = stbi_load(imagePath.c_str(), &width, &height, &nrChannels, 0);

		// check if the data is valid
		m_assert(raw_data, "Could not load pixel data from: '" + imagePath + "'\n");

		// put all the data into an std::vector.
		u64 bufferSize = width * height * nrChannels;
		std::vector<u8> data(bufferSize);
		for (u64 i = 0; i < bufferSize; i++) data[i] = raw_data[i];

		// free the raw_data pointer.
		stbi_image_free(raw_data);

		// return pixel data
		return data;
	}
	std::vector<u8> LoadPixelData(const u8* ptr, u64 size, i32& width, i32& height, i32& nrChannels) {

		// load data from disk.
		u8* raw_data = stbi_load_from_memory(ptr, size, &width, &height, &nrChannels, 0);

		// check if the data is valid
		m_assert(raw_data, "Could not load pixel data from memory\n");

		// put all the data into an std::vector.
		u64 bufferSize = width * height * nrChannels;
		std::vector<u8> data(bufferSize);
		for (u64 i = 0; i < bufferSize; i++) data[i] = raw_data[i];

		// free the raw_data pointer.
		stbi_image_free(raw_data);

		// return pixel data
		return data;
	}

#pragma endregion LoadPixelData


#pragma region Texture

	TextureOpts MapIntenal(TextureFormat engineFormat) {
		TextureOpts result = {};

		switch (engineFormat) {

		case TextureFormat::R:
			result.size = 1;
			result.internalFormat = GL_R8;
			result.generalFormat = GL_RED;
			result.dataType = GL_UNSIGNED_BYTE;
			break;
		case TextureFormat::RG:
			result.size = 2;
			result.internalFormat = GL_RG8;
			result.generalFormat = GL_RG;
			result.dataType = GL_UNSIGNED_BYTE;
			break;
		case TextureFormat::RGB:
			result.size = 3;
			result.internalFormat = GL_RGB8;
			result.generalFormat = GL_RGB;
			result.dataType = GL_UNSIGNED_BYTE;
			break;
		case TextureFormat::RGBA:
			result.size = 4;
			result.internalFormat = GL_RGBA8;
			result.generalFormat = GL_RGBA;
			result.dataType = GL_UNSIGNED_BYTE;
			break;

		case TextureFormat::R32UI:
			result.size = 4;
			result.internalFormat = GL_R32UI;
			result.generalFormat = GL_RED_INTEGER;
			result.dataType = GL_UNSIGNED_INT;
			break;
		case TextureFormat::RGBA16F:
			result.size = 8;
			result.internalFormat = GL_RGBA16F;
			result.generalFormat = GL_RGBA;
			result.dataType = GL_HALF_FLOAT;
			break;
		case TextureFormat::RGBA32F:
			result.size = 16;
			result.internalFormat = GL_RGBA32F;
			result.generalFormat = GL_RGBA;
			result.dataType = GL_FLOAT;
			break;

		case TextureFormat::D32:
			result.size = 4;
			result.internalFormat = GL_DEPTH_COMPONENT32F;
			result.generalFormat = GL_DEPTH_COMPONENT;
			result.dataType = GL_FLOAT;
			break;
		case TextureFormat::D24S8:
			result.size = 4;
			result.internalFormat = GL_DEPTH24_STENCIL8;
			result.generalFormat = GL_DEPTH_STENCIL;
			result.dataType = GL_UNSIGNED_INT_24_8;
			break;

		default:
			m_assert(0, "Invalid texture format!!!");
		}

		return result;
	}


	Texture::~Texture() {
		if (id != 0) {
			glDeleteTextures(1, &id);
			std::cout << "\033[1;31mDestroyed Texture\033[0m\n";
		}
	}

	Ref<Texture> Texture::Load(const TextureLoadConfig& loadConfig, const TextureSettings& settings) {

		// get then set the pixel data
		i32 w = 0, h = 0, nrC = 0;
		std::vector<u8> pixel_data;

		switch (loadConfig.type) {
		case TextureLoadType::DISK:
			pixel_data = LoadPixelData(loadConfig.imagePath, w, h, nrC);
			break;

		case TextureLoadType::MEMORY:
			pixel_data = LoadPixelData(loadConfig.imagePtr, loadConfig.imageDataSize, w, h, nrC);
			break;

		default:
			m_assert(0, "Invalid load 'TextureLoadType'");
			break;
		}

		// Create a new Texture
		TextureCreateConfig createConfig = {};
		createConfig.Width = w;
		createConfig.Height = h;
		createConfig.Channels = (TextureFormat)nrC;

		Ref<Texture> texture = Create(createConfig, settings);

		// Set the new Texture's data.
		texture->SetPixelData(pixel_data);

		// Return the new Texture.
		return texture;
	}

	Ref<Texture> Texture::Create(const TextureCreateConfig& createConfig, const TextureSettings& settings) {

		// Generate OpenGL Texture ID
		u32 texID = 0;
		glGenTextures(1, &texID);
		glBindTexture(GL_TEXTURE_2D, texID);

		// Set texture configurations.
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, (GLuint)settings.WRAP_S);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, (GLuint)settings.WRAP_T);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, (GLuint)settings.MIN_FILTER);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, (GLuint)settings.MAG_FILTER);

		// Set texture swizzle (for single-channel textures)
		if (createConfig.Channels == TextureFormat::R) {
			GLint swizzle[4] = { GL_ONE, GL_ONE, GL_ONE, GL_RED };		// map r, g, and b to 1.0 then a to RED
			glTextureParameteriv(texID, GL_TEXTURE_SWIZZLE_RGBA, swizzle);
		}

		// Create a new Texture
		Ref<Texture> texture = MakeRef<Texture>();
		texture->id = texID;
		texture->width = createConfig.Width;
		texture->height = createConfig.Height;
		texture->nrChannels = (i32)createConfig.Channels;

		// Return the new Texture.
		std::cout << "\033[1;32mCreated Texture\033[0m\n";
		return texture;
	}

	void Texture::SetPixelData(std::vector<u8>& pixelData) const {

		// Check if the texture has a valid OpenGL texture ID.
		m_assert((id != 0), "Attempting to write to an uninitialized texture!");
		m_assert((width * height * nrChannels == pixelData.size()), "Texture size and pixel data size mismatch!");

		// Get the texture format, internal format and type.
		TextureOpts info = MapIntenal((TextureFormat)nrChannels);

		// Set the pixel data then generate a mipmap.
		glBindTexture(GL_TEXTURE_2D, id);
		glTexImage2D(GL_TEXTURE_2D, 0, info.internalFormat, width, height, 0, info.generalFormat, info.dataType, pixelData.data());
		glGenerateMipmap(GL_TEXTURE_2D);
	}


	u32 Texture::getID() const {
		return id;
	}
	ivec2 Texture::getSize() const {
		return ivec2(width, height);
	}
	i32 Texture::getChannelCnt() const {
		return nrChannels;
	}

#pragma endregion Texture


#pragma region CubeMap

	CubeMap::~CubeMap() {
		if (id != 0) {
			glDeleteTextures(1, &id);
			std::cout << "\033[1;31mDestroyed CubeMap Texture\033[0m\n";
		}
	}

	Ref<CubeMap> CubeMap::Load(const CubeMapLoadConfig& loadConfig, const TextureSettings& settings) {


		// Get pixel data
		TextureCreateConfig createConfig = {};
		std::array<std::vector<u8>, 6> cubeData;

		// Set up all 6 CubeMap Textures.
		for (u64 i = 0; i < 6; i++) {

			// get pixel data from disk
			i32 w = 0, h = 0, nrC = 0;
			cubeData[i] = LoadPixelData(loadConfig.imagePaths[i], w, h, nrC);

			// first iteration
			if (i == 0) {
				createConfig.Width = w;
				createConfig.Height = h;
				createConfig.Channels = (TextureFormat)nrC;
			}
			else {
				// validation
				m_assert((createConfig.Width == w && createConfig.Height == h && (i32)createConfig.Channels == nrC), "All cube map images should have the same size and format!");
			}
		}

		// Create and bind empty cubemap
		Ref<CubeMap> cubeMap = Create(createConfig, settings);
		glBindTexture(GL_TEXTURE_CUBE_MAP, cubeMap->id);

		// Set pixel data for each cubeMap texture
		for (u64 i = 0; i < 6; i++) cubeMap->SetPixelData(i, cubeData[i]);

		// Return the cubeMap.
		return cubeMap;
	}

	Ref<CubeMap> CubeMap::Create(const TextureCreateConfig& createConfig, const TextureSettings& settings) {

		// Generate OpenGL CubeMap ID
		u32 cubeMapID = 0;
		glGenTextures(1, &cubeMapID);
		glBindTexture(GL_TEXTURE_CUBE_MAP, cubeMapID);

		// Make the cubeMap
		Ref<CubeMap> cubeMap = MakeRef<CubeMap>();
		cubeMap->id = cubeMapID;
		cubeMap->width = createConfig.Width;
		cubeMap->height = createConfig.Height;
		cubeMap->nrChannels = (i32)createConfig.Channels;

		// Set texture configurations.
		glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_S, (GLuint)settings.WRAP_S);
		glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_T, (GLuint)settings.WRAP_T);
		glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_R, (GLuint)settings.WRAP_R);
		glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, (GLuint)settings.MIN_FILTER);
		glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, (GLuint)settings.MAG_FILTER);

		// Set texture swizzle (for single-channel textures)
		if (createConfig.Channels == TextureFormat::R) {
			GLint swizzle[4] = { GL_ONE, GL_ONE, GL_ONE, GL_RED };		// map r, g, and b to 1.0 then a to RED
			glTextureParameteriv(cubeMapID, GL_TEXTURE_SWIZZLE_RGBA, swizzle);
		}

		// Return the new CubeMap.
		std::cout << "\033[1;32mCreated CubeMap\033[0m\n";
		return cubeMap;
	}

	void CubeMap::SetPixelData(i32 index, std::vector<u8>& pixelData) const {

		// validation
		m_assert((0 <= index && index <= 5), "CubeMap texture indices range from 0..5 but u attempted to access index " + std::to_string(index));
		m_assert((id != 0), "Attempting to write to an uninitialized cubeMap!");
		m_assert((width * height * nrChannels == pixelData.size()), "Texture size and pixel data size mismatch!");


		// Get the texture format, internal format and type.
		TextureOpts info = MapIntenal((TextureFormat)nrChannels);

		// Set the pixel data then generate a mipmap. I'm expecting the cubeMap to already be bound.
		glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_X + index, 0, info.internalFormat, width, height, 0, info.generalFormat, info.dataType, pixelData.data());
	}

	u32 CubeMap::getID(i32 index) const {
		m_assert((0 <= index && index <= 5), "CubeMap texture indices range from 0..5 but u attempted to access index " + std::to_string(index));
		return id;
	}
	ivec2 CubeMap::getSize() const {
		return ivec2(width, height);
	}
	i32 CubeMap::getChannelCnt() const {
		return nrChannels;
	}

#pragma endregion CubeMap

} // MK