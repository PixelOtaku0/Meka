#pragma once

#include "config.hpp"
#include "asset_base.hpp"
#include <glad/glad.h>

namespace MK {

	// Texture wrapping types.
	enum class TextureWrap : u32 {
		REPEAT					= GL_REPEAT,										// Repeat the texture (default). useful for 'fract' tiling.
		MIRRORED_REPEAT			= GL_MIRRORED_REPEAT,								// Mirrors texture with each repeat.
		CLAMP_TO_EDGE			= GL_CLAMP_TO_EDGE,									// Clamp to edge
	};

	enum class TextureMinFilter : u32 {
		NEAREST					= GL_NEAREST,
		NEAREST_MIPMAP_NEAREST	= GL_NEAREST_MIPMAP_NEAREST,
		NEAREST_MIPMAP_LINEAR	= GL_NEAREST_MIPMAP_LINEAR,
		LINEAR					= GL_LINEAR,
		LINEAR_MIPMAP_NEAREST	= GL_LINEAR_MIPMAP_NEAREST,
		LINEAR_MIPMAP_LINEAR	= GL_LINEAR_MIPMAP_LINEAR,
	};

	enum class TextureMagFilter : u32 {
		NEAREST					= GL_NEAREST,
		LINEAR					= GL_LINEAR,
	};

	enum class TextureChannels : u32 {
		R = 1,																		// 1-component texture with only a RED channel
		RG,																			// 2-component texture with a RED and GREEN channel
		RGB,																		// 3-component texture with a RED, GREEN and BLUE channel
		RGBA,																		// 4-component texture with a RED, GREEN, BLUE and ALPHA channel (default)
	};

	enum class TextureLoadType {
		DISK,																		// Load texture from disk
		MEMORY,																		// Load texture from memory
	};

	// Configurable settings ALL textures require. TODO: Add a format member to this struct.
	struct TextureSettings {
		TextureWrap WRAP_S			= TextureWrap::REPEAT;							// X axis wrapping settings.
		TextureWrap WRAP_T			= TextureWrap::REPEAT;							// Y axis wrapping settings.
		TextureMinFilter MIN_FILTER = TextureMinFilter::NEAREST_MIPMAP_LINEAR;		// Minimize filter.
		TextureMagFilter MAG_FILTER = TextureMagFilter::LINEAR;						// Magnification filter.
	};

	// Configuration settings used when loading a texture from disk;
	struct TextureLoadConfig {
		TextureLoadType type = TextureLoadType::DISK;

		str imagePath = "";															// The path to the image on disk. used only when loading texture data from disk
		const u8* imagePtr = nullptr;												// The pointer to the image data in memory. used only when loading texture data from memory.
		u64 imageDataSize = 0;														// The size in bytes of the image data in memory. used only when loading texture data from memory.
	};

	// Configuration settings used when creating a procedural texture.
	struct TextureCreateConfig {
		i32 Width = 16;																// the width of the texture.
		i32 Height = 16;															// the height of the texture.
		TextureChannels Channels = TextureChannels::RGBA;							// number of Channels.
	};

	class Texture : public Asset {
	public:
		Texture() = default;
		~Texture();

		// create a texture using data from an image in disk.
		static Ref<Texture> Load(const TextureLoadConfig& loadConfig, const TextureSettings& settings);

		// create an empty texture.
		static Ref<Texture> Create(const TextureCreateConfig& createConfig, const TextureSettings& settings);

		// load pixel data from an image on disk.
		static std::vector<u8> LoadPixelData(str imagePath, i32& width, i32& height, i32& nrChannels);

		// load pixel data from memory.
		static std::vector<u8> LoadPixelData(const u8* ptr, u64 size, i32& width, i32& height, i32& nrChannels);

		// set a texture's pixel data
		void SetPixelData(std::vector<u8>& pixeldata) const;

		u32 getID() const;															// get the OpenGL texture ID
		ivec2 getSize() const;														// get the dimensions
		i32 getChannelCnt() const;													// get the channel count

	private:
		u32 id = 0;																	// The OpenGL texture ID
		i32 width = 1;																// The texture's width
		i32 height = 1;																// the tetxure's height
		i32 nrChannels = 1;															// the number of channels the texture has
	};

} // MK