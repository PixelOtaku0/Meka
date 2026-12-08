
#include <utils.hpp>
#include <graphics/texture.hpp>

#define STB_IMAGE_IMPLEMENTATION
#include <stb_image/stb_image.h>


namespace mk {

#pragma region LoadPixelData

	std::vector<u8> LoadPixelData(path imagePath, i32& width, i32& height, i32& Format, bool flipHorizontal) {

		// load data from disk.
		if (flipHorizontal) stbi_set_flip_vertically_on_load(true);
		u8* raw_data = stbi_load(imagePath.string().c_str(), &width, &height, &Format, 0);
		if (flipHorizontal) stbi_set_flip_vertically_on_load(false);

		// check if the data is valid
		MK_ASSERT(raw_data, "Texture", "Could not load pixel data from: '{}'", imagePath.string());

		// put all the data into an std::vector.
		u64 bufferSize = width * height * Format;
		std::vector<u8> data(bufferSize);
		for (u64 i = 0; i < bufferSize; i++) data[i] = raw_data[i];

		// free the raw_data pointer.
		stbi_image_free(raw_data);

		// return pixel data
		return data;
	}
	std::vector<u8> LoadPixelData(const u8* ptr, u64 size, i32& width, i32& height, i32& Format, bool flipHorizontal) {

		// load data from disk.
		if (flipHorizontal) stbi_set_flip_vertically_on_load(true);
		u8* raw_data = stbi_load_from_memory(ptr, size, &width, &height, &Format, 0);
		if (flipHorizontal) stbi_set_flip_vertically_on_load(false);

		// check if the data is valid
		MK_ASSERT(raw_data, "Texture", "Could not load pixel data from memory");

		// put all the data into an std::vector.
		u64 bufferSize = width * height * Format;
		std::vector<u8> data(bufferSize);
		for (u64 i = 0; i < bufferSize; i++) data[i] = raw_data[i];

		// free the raw_data pointer.
		stbi_image_free(raw_data);

		// return pixel data
		return data;
	}

#pragma endregion LoadPixelData


#pragma region Texture

	TextureOpts MapInternal(TextureFormat engineFormat) {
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

		case TextureFormat::SRGB:
			result.size = 3;
			result.internalFormat = GL_SRGB8;
			result.generalFormat = GL_RGB;
			result.dataType = GL_UNSIGNED_BYTE;
			break;
		case TextureFormat::SRGBA:
			result.size = 4;
			result.internalFormat = GL_SRGB8_ALPHA8;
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
			MK_ASSERT(0, "Texture", "Invalid texture format!!!");
		}

		return result;
	}


	Texture::~Texture() {
		if (id != 0) glDeleteTextures(1, &id);
	}

	Ref<Texture> Texture::Load(path imagePath, const TextureLoadConfig& loadConfig, const TextureSettings& settings) {

		// get then set the pixel data
		i32 w = 0, h = 0, nrC = 0;
		std::vector<u8> pixel_data;

		switch (loadConfig.type) {
		case TextureLoadType::DISK:
			pixel_data = LoadPixelData(imagePath, w, h, nrC);
			break;

		case TextureLoadType::MEMORY:
			pixel_data = LoadPixelData(loadConfig.imagePtr, loadConfig.imageDataSize, w, h, nrC);
			break;

		default:
			MK_ASSERT(0, "Texture", "Invalid 'TextureLoadType'");
			break;
		}

		// Create a new Texture
		TextureCreateConfig createConfig = {};
		createConfig.Width = w;
		createConfig.Height = h;
		createConfig.Format = (TextureFormat)nrC;

		switch (nrC) {
		case 1:
			createConfig.Format = TextureFormat::R;
			break;
		case 2:
			createConfig.Format = TextureFormat::RG;
			break;
		case 3:
			createConfig.Format = (loadConfig.sRGB) ? TextureFormat::SRGB : TextureFormat::SRGB;
			break;
		case 4:
			createConfig.Format = (loadConfig.sRGB) ? TextureFormat::SRGBA : TextureFormat::SRGBA;
			break;

		default:
			MK_ASSERT(0, "Texture", "Failed to load texture. Unsupported channel count");
		}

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

		// Set texture swizzle
		GLint swizzle[4] = {(GLint)settings.SWIZZLE.R, (GLint)settings.SWIZZLE.G, (GLint)settings.SWIZZLE.B, (GLint)settings.SWIZZLE.A};
		glTextureParameteriv(texID, GL_TEXTURE_SWIZZLE_RGBA, swizzle);

		// Create a new Texture
		Ref<Texture> texture = MakeRef<Texture>();
		texture->id = texID;
		texture->width = createConfig.Width;
		texture->height = createConfig.Height;
		texture->Format = (i32)createConfig.Format;

		// Set default texture data (This is necessary for Compute Shaders and other thinigies that write directly to textures)
		TextureOpts info = MapInternal(createConfig.Format);
		std::vector<u8> data( createConfig.Width * createConfig.Height * info.size, 0 );
		texture->SetPixelData(data);

		// Return the new Texture.
		return texture;
	}

	void Texture::SetPixelData(std::vector<u8>& pixelData) const {

		// Check if the texture has a valid OpenGL texture ID.
		MK_ASSERT((id != 0), "Texture", "Attempting to write to an uninitialized texture!");
		
		// Get the texture format, internal format and type.
		TextureOpts info = MapInternal((TextureFormat)Format);

		// Check if the texture size and the provided data match.
		MK_ASSERT((width * height * info.size == pixelData.size()), "Texture", "Texture size and pixel data size mismatch!");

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
		return Format;
	}

#pragma endregion Texture

} // mk