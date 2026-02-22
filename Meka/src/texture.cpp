#include <texture.hpp>

#define STB_IMAGE_IMPLEMENTATION
#include <stb_image/stb_image.h>
#include <glad/glad.h>



namespace MK {

	Ref<Texture> createTexture(const char* imagePath, TexConfig cfg) {

        // get then set the pixel data
        i32 width, height, nrChannels;
        u8* pixel_data = LoadPixelData(imagePath, width, height, nrChannels);

        // Create a new Texture
        Ref<Texture> tex = createTexture(width, height, nrChannels, cfg);
        tex->imagePath = imagePath;

        // Set the new Texture's data.
        setTextureData(tex, pixel_data);

        // Free the PixelData
        DeletePixelData(pixel_data);

        // Return the new Sprocket Texture.
        return tex;
	}
	Ref<Texture> createTexture(i32 width, i32 height, i32 nrChannels, TexConfig cfg) {

        // Generate OpenGL Texture ID
        u32 texID = 0;
        glGenTextures(1, &texID);
        glBindTexture(GL_TEXTURE_2D, texID);

        // Set texture wrap/filter options. TODO: Implement a TexConfig thingy for this.
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_R, cfg.WRAP_R);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, cfg.WRAP_S);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, cfg.WRAP_T);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, cfg.MIN_FILTER);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, cfg.MAX_FILTER);

        // Create a new Sprocket Texture
        Ref<Texture> tex = MakeRef<Texture>();
        tex->id = texID;
        tex->width = width;
        tex->height = height;
        tex->nrChannels = nrChannels;

        // Return the new Sprocket Texture.
        return tex;
	}


	void setTextureData(Ref<Texture> texture, const void* pixel_data) {

        // Check if the Texture has a registered OpenGL Texture ID.
        if (texture->id != 0) {

            // get the format of the texture
            GLenum format;
            GLenum internal_format;

            if (texture->nrChannels == 1) {
                format = GL_R8;
                internal_format = GL_RED;
                glPixelStorei(GL_UNPACK_ALIGNMENT, 1);      // Important for 1 byte rows. This prevents corruption a bit later.

                glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_SWIZZLE_R, GL_RED);
                glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_SWIZZLE_G, GL_ONE);
                glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_SWIZZLE_B, GL_ONE);
                glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_SWIZZLE_A, GL_ONE);
            }
            else if (texture->nrChannels == 3) {
                format = internal_format = GL_RGB;
            }
            else if (texture->nrChannels == 4) {
                format = internal_format = GL_RGBA;
            }

            // Set the pixel data then generate a mipmap.
            glTexImage2D(GL_TEXTURE_2D, 0, format, texture->width, texture->height, 0, internal_format, GL_UNSIGNED_BYTE, pixel_data);
            glGenerateMipmap(GL_TEXTURE_2D);
        }
	}
	void setTextureData(Ref<Texture> texture, u32 format, const void* pixel_data) {

        // Check if the Texture has a registered OpenGL Texture ID.
        if (texture->id != 0) {

            // Set the pixel data then generate a mipmap.
            glTexImage2D(GL_TEXTURE_2D, 0, format, texture->width, texture->height, 0, format, GL_UNSIGNED_BYTE, pixel_data);
            glGenerateMipmap(GL_TEXTURE_2D);
        }
	}


	void freeTexture(Ref<Texture> texture) {
        if (texture) {
            if (texture->id != 0) glDeleteTextures(1, &texture->id);
            texture->id = 0;
        }
	}


	u8* LoadPixelData(const char* image_path, i32& width, i32& height, i32& nrChannels) {

        // Get the pixel data using stb_image, assert if we failed to load the image, then return the data if we didn't fail to load the data.
        u8* data = stbi_load(image_path, &width, &height, &nrChannels, 0);

        if (data == nullptr) std::cout << "Failed to load image: " << image_path << std::endl;
        return data;
	}
	void DeletePixelData(u8* pixel_data) {
        stbi_image_free(pixel_data);
	}

} // MK