#pragma once

#include <array>

#include <core.hpp>
#include <asset_base.hpp>
#include <glad/glad.h>

namespace mk {

	// Texture wrapping types.
	enum class TextureWrap : u32 {
		REPEAT					= GL_REPEAT,										// Repeat the texture (default). useful for 'fract' tiling.
		MIRRORED_REPEAT			= GL_MIRRORED_REPEAT,								// Mirrors texture with each repeat.
		CLAMP_TO_EDGE			= GL_CLAMP_TO_EDGE,									// Clamp to edge
	};


	// Texture Minification Filter options
	enum class TextureMinFilter : u32 {
		NEAREST					= GL_NEAREST,
		NEAREST_MIPMAP_NEAREST	= GL_NEAREST_MIPMAP_NEAREST,
		NEAREST_MIPMAP_LINEAR	= GL_NEAREST_MIPMAP_LINEAR,
		LINEAR					= GL_LINEAR,
		LINEAR_MIPMAP_NEAREST	= GL_LINEAR_MIPMAP_NEAREST,
		LINEAR_MIPMAP_LINEAR	= GL_LINEAR_MIPMAP_LINEAR,
	};


	// Texture Magnification Filter options
	enum class TextureMagFilter : u32 {
		NEAREST					= GL_NEAREST,
		LINEAR					= GL_LINEAR,
	};


	// Sampled channel
	enum class TextureChannel : u32 {
		R						= GL_RED,
		G						= GL_GREEN,
		B						= GL_BLUE,
		A						= GL_ALPHA,
		ZERO					= GL_ZERO,
		ONE						= GL_ONE,
	};


	// Texture channel swizzle options
	struct TextureSwizzle {
		TextureChannel R		= TextureChannel::R;
		TextureChannel G		= TextureChannel::G;
		TextureChannel B		= TextureChannel::B;
		TextureChannel A		= TextureChannel::A;
	};


	inline constexpr TextureSwizzle SwizzleDefault		= { TextureChannel::R,		TextureChannel::G,		TextureChannel::B,		TextureChannel::A };
	inline constexpr TextureSwizzle SwizzleGray			= { TextureChannel::R,		TextureChannel::G,		TextureChannel::B,		TextureChannel::A };
	inline constexpr TextureSwizzle SwizzleGrayAlpha	= { TextureChannel::R,		TextureChannel::G,		TextureChannel::B,		TextureChannel::A };
	inline constexpr TextureSwizzle SwizzleMask			= { TextureChannel::ONE,	TextureChannel::ONE,	TextureChannel::ONE,	TextureChannel::R };
	inline constexpr TextureSwizzle SwizzleBGRA			= { TextureChannel::B,		TextureChannel::G,		TextureChannel::R,		TextureChannel::A };


	// Texture Format options
	enum class TextureFormat : u32 {
		NONE = 0,

		R,																			// 1-component texture with only a RED channel (1-byte per color)
		RG,																			// 2-component texture with a RED and GREEN channel (2-bytes per color)
		RGB,																		// 3-component texture with a RED, GREEN and BLUE channel (3-bytes per color)
		RGBA,																		// 4-component texture with a RED, GREEN, BLUE and ALPHA channel (4-bytes per color)

		SRGB,																		// 3-component texture with a RED, GREEN and BLUE channel (3-bytes per color) sampled in sRGB space
		SRGBA,																		// 4-component texture with a RED, GREEN, BLUE and ALPHA channel (4-bytes per color) sampled in sRGB space

		R32UI,																		// 1-component texture with only a RED channel (4-byte unsigned integer)
		RGBA16F,																	// 4-component texture with a RED, GREEN, BLUE and ALPHA channel (16-bytes per color)
		RGBA32F,																	// 4-component texture with a RED, GREEN, BLUE and ALPHA channel (32-bytes per color)

		D32,																		// High precision depth texture (32-bytes per depth value)
		D24S8,																		// Standard depth texture (24-bytes per depth value and 8-bytes per stencil value)
	};


	enum class TextureLoadType {
		DISK,																		// Load texture from disk
		MEMORY,																		// Load texture from memory
	};


	// Configurable settings ALL textures require. TODO: Add a format member to this struct.
	struct TextureSettings {
		TextureWrap WRAP_S			= TextureWrap::REPEAT;							// X axis wrapping settings.
		TextureWrap WRAP_T			= TextureWrap::REPEAT;							// Y axis wrapping settings.
		TextureWrap WRAP_R			= TextureWrap::REPEAT;							// Z axis wrapping settings. (Only used in cubeMaps)
		TextureMinFilter MIN_FILTER = TextureMinFilter::NEAREST_MIPMAP_LINEAR;		// Minimize filter.
		TextureMagFilter MAG_FILTER = TextureMagFilter::LINEAR;						// Magnification filter.
		TextureSwizzle SWIZZLE		= SwizzleDefault;
	};


	// Configuration settings used for when loading a texture.
	struct TextureLoadConfig {
		TextureLoadType type = TextureLoadType::DISK;
		bool sRGB = false;
		const u8* imagePtr = nullptr;												// The pointer to the image data in memory. used only when loading texture data from memory.
		u64 imageDataSize = 0;														// The size in bytes of the image data in memory. used only when loading texture data from memory.
	};


	// Configuration settings used when creating a procedural texture.
	struct TextureCreateConfig {
		i32 Width = 1;																// the width of the texture.
		i32 Height = 1;																// the height of the texture.
		TextureFormat Format		= TextureFormat::RGBA;							// the texture format
		u64 Swizzle = 0;															// the texture swizzle, determines what color data goes into what channels.
	};

	// load pixel data from an image on disk.
	std::vector<u8> LoadPixelData(path imagePath, i32& width, i32& height, i32& Format, bool flipHorizontal = true);

	// load pixel data from memory.
	std::vector<u8> LoadPixelData(const u8* ptr, u64 size, i32& width, i32& height, i32& Format, bool flipHorizontal = true);

	// map texture format to internal
	struct TextureOpts {
		u8 size = 0;
		GLenum internalFormat = 0;
		GLenum generalFormat = 0;
		GLenum dataType = 0;
	};

	// Interpret engine format to Intenal OpenGL texture format + some other info.
	TextureOpts MapInternal(TextureFormat engineFormat);

	// An abstraction of the OpenGL texture object
	class Texture : public Asset {
	public:
		Texture() = default;
		~Texture();

		// create a texture using data from an image in disk.
		static Ref<Texture> Load(path imagePath, const TextureLoadConfig& loadConfig, const TextureSettings& settings);

		// create an empty texture.
		static Ref<Texture> Create(const TextureCreateConfig& createConfig, const TextureSettings& settings);

		// set a texture's pixel data
		void SetPixelData(std::vector<u8>& pixeldata) const;

		u32 getID() const;															// get the OpenGL texture ID
		ivec2 getSize() const;														// get the dimensions
		i32 getChannelCnt() const;													// get the channel count

	private:
		u32 id = 0;																	// The OpenGL texture ID
		i32 width = 1;																// The texture's width
		i32 height = 1;																// the tetxure's height
		i32 Format = 1;																// the number of channels the texture has
	};

} // mk