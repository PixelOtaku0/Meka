#pragma once

#include "config.hpp"

namespace MK {

	struct TexConfig {
		i32 WRAP_R = 0x2901;
		i32 WRAP_S = 0x2901;
		i32 WRAP_T = 0x2901;
		i32 MIN_FILTER = 0x2600;
		i32 MAX_FILTER = 0x2600;
	};

	struct Texture {

		u32 id = 0;							// The OpenGL texture id
		i32 width = 0;						// The width of the texture
		i32 height = 0;						// The height of the texture
		i32 nrChannels = 0;					// The number of channels in the texture

		const char* imagePath = "";			// The path to the physical file in disk.

		Texture() = default;
	};


	Ref<Texture> createTexture(const char* imagePath, TexConfig cfg = {});										// create a texture using image data from disk.
	Ref<Texture> createTexture(i32 width, i32 height, i32 nrChannels, TexConfig cfg = {});						// create an empty texture with certain dimensions and channel count.


	void setTextureData(Ref<Texture> texture, const void* pixel_data);						// set a texture's data.
	void setTextureData(Ref<Texture> texture, u32 format, const void* pixel_data);			// set a texture's data.


	void freeTexture(Ref<Texture> texture);													// free a texture from memory.


	u8* LoadPixelData(const char* image_path, i32& width, i32& height, i32& nrChannels);	// load pixel data from and image in memory.
	void DeletePixelData(u8* pixel_data);													// delete pixel data from memory.

} // MK