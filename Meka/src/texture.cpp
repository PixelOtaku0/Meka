#include <texture.hpp>

#define STB_IMAGE_IMPLEMENTATION
#include <stb_image/stb_image.h>


namespace MK {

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
		createConfig.Channels = (TextureChannels)nrC;

		Ref<Texture> texture = Create(createConfig, settings);

		// Set the new Texture's data.
		texture->SetPixelData(pixel_data);

		// Return the new Sprocket Texture.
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
		if (createConfig.Channels == TextureChannels::R) {
			GLint swizzle[4] = {GL_ONE, GL_ONE, GL_ONE, GL_RED};		// map r, g, and b to 1.0 then a to RED
			glTextureParameteriv(texID, GL_TEXTURE_SWIZZLE_RGBA, swizzle);
		}

		// Create a new Texture
		Ref<Texture> texture = MakeRef<Texture>();
		texture->id = texID;
		texture->width = createConfig.Width;
		texture->height = createConfig.Height;
		texture->nrChannels = (i32)createConfig.Channels;

		// Return the new Sprocket Texture.
		std::cout << "\033[1;32mCreated Texture\033[0m\n";
		return texture;
	}

	std::vector<u8> Texture::LoadPixelData(str imagePath, i32& width, i32& height, i32& nrChannels) {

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
	std::vector<u8> Texture::LoadPixelData(const u8* ptr, u64 size, i32& width, i32& height, i32& nrChannels) {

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

	void Texture::SetPixelData(std::vector<u8>& pixelData) const {

		// Check if the texture has a valid OpenGL texture ID.
		m_assert((id != 0), "Attempting to write to an uninitialized texture!");
		m_assert((width * height * nrChannels == pixelData.size()), "Texture size and pixel data size mismatch!");

		// Figure out the texture's format
		GLenum format;
		GLenum internal_format;

		// TODO: Actually add a format member to the TextureSettings struct.
		switch (nrChannels) {
		case 1:
			format = GL_RED;
			internal_format = GL_R8;
			break;

		case 2:
			format = GL_RG;
			internal_format = GL_RG8;
			break;

		case 3:
			format = GL_RGB;
			internal_format = GL_RGB8;
			break;

		case 4:
			format = GL_RGBA;
			internal_format = GL_RGBA8;
			break;

		default:
			return;
		}

		// Set the pixel data then generate a mipmap.
		glBindTexture(GL_TEXTURE_2D, id);
		glTexImage2D(GL_TEXTURE_2D, 0, internal_format, width, height, 0, format, GL_UNSIGNED_BYTE, pixelData.data());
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


} // MK