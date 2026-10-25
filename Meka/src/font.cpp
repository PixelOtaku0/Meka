
#include <font.hpp>
#include <utils.hpp>
#include <graphics/texture.hpp>
#include <systems/assetManager.hpp>

#include <ft2build.h>
#include FT_FREETYPE_H
#include <glad/glad.h>


namespace mk {

	Ref<Font> Font::Load(path fontPath, const FontLoadConfig& loadConfig) {

		// make the font reference.
		Ref<Font> font = MakeRef<Font>();

		// Initialize FreeType
		FT_Library ft;
		if (FT_Init_FreeType(&ft)) {
			MK_ASSERT(0, "Font", "Failed to initialize FreeType!");
		}

		// Load the font face.
		FT_Face face;
		if (FT_New_Face(ft, fontPath.lexically_normal().string().c_str(), 0, &face)) {
			FT_Done_FreeType(ft);
			MK_ASSERT(0, "Font", "Failed to load font from ''{}", fontPath.string());
		}

		str name = fontPath.filename().string();

		// Set the pixel sizes we'll be loading.
		FT_Set_Pixel_Sizes(face, 0, loadConfig.fontSize);
		font->lineHeight = static_cast<f32>(loadConfig.fontSize);

		// Texture generation data.
		i32 padding = 2;
		i32 cursorX = padding;
		i32 cursorY = padding;
		i32 rowHeight = 0;

		std::vector<u8> texBuffer((loadConfig.atlasSize * loadConfig.atlasSize), 0);

		// Iterate through every printable ACSII (32-126) character and create the Glyph with the appropriate data.
		for (unsigned char c = 32; c <= 126; c++) {

			// Load the right glyph
			if (FT_Load_Char(face, c, FT_LOAD_RENDER)) {
				// The character doesn't exist in the font so skip it.
				continue;
			}

			Glyph g = {};
			g.size = { face->glyph->bitmap.width, face->glyph->bitmap.rows };
			g.bearing = { face->glyph->bitmap_left, face->glyph->bitmap_top };
			g.advance = face->glyph->advance.x >> 6;

			// Check if we can fit another glyph in the atlas.
			if ((cursorX + g.size.x + padding) > loadConfig.atlasSize) {
				cursorX = padding;
				cursorY += rowHeight + padding;
				rowHeight = 0;

				if ((cursorY + g.size.y + padding) > loadConfig.atlasSize) {

					// There's no more space in the font atlas.
					// Uninitialize Face and FreeType.
					FT_Done_Face(face);
					FT_Done_FreeType(ft);
					MK_ASSERT(0, "Font", "Failed to generate font atlas for: '{}'. font atlas overflow, consider increasing the size of the font!", fontPath.string());
				}
			}

			// Compute UVs
			g.uv0.x = (f32)cursorX / (f32)loadConfig.atlasSize;
			g.uv0.y = (f32)cursorY / (f32)loadConfig.atlasSize;
			g.uv1.x = (f32)(cursorX + g.size.x) / (f32)loadConfig.atlasSize;
			g.uv1.y = (f32)(cursorY + g.size.y) / (f32)loadConfig.atlasSize;

			// Copy Glyph bitmap into Texture Buffer at cursorX, cursorY
			for (i32 y = 0; y < (i32)g.size.y; y++) {
				for (i32 x = 0; x < (i32)g.size.x; x++) {

					// copy the data from the glyph onto the texture buffer
					// NB: The FreeType glyph's bitmap uses 'x + pitch * y' for indexing
					texBuffer[(cursorX + x) + loadConfig.atlasSize * (cursorY + y)] = face->glyph->bitmap.buffer[x + face->glyph->bitmap.pitch * y];
				}
			}

			// Update cursor.
			cursorX += g.size.x + padding;
			rowHeight = std::max(rowHeight, (i32)g.size.y);
			font->lineHeight = std::max(font->lineHeight, (f32)rowHeight);

			// Add the glyph into the glyph map.
			font->glyphs[c] = g;
		}

		// Create texture and set the pixel data
		TextureCreateConfig createConfig = {};
		createConfig.Width = loadConfig.atlasSize;
		createConfig.Height = loadConfig.atlasSize;
		createConfig.Format = TextureFormat::R;

		TextureSettings settings = {};
		settings.SWIZZLE = SwizzleMask;

		font->atlasHandle = AssetManager::makeTexture(name + "_fontAtlas", createConfig, settings);
		Ref<Texture> atlasTexture = AssetManager::getTexture(font->atlasHandle);

		atlasTexture->SetPixelData(texBuffer);

		// On success, unload FreeType stuff.
		FT_Done_Face(face);
		FT_Done_FreeType(ft);

		// return font
		return font;
	}

	AssetHandle Font::getAtlasHandle() const {
		return atlasHandle;
	}
	Glyph Font::getGlyph(char character) {
		if (glyphs.find(character) != glyphs.end()) return glyphs[character];
		return {};
	}
	f32 Font::getLineHeight() const {
		return lineHeight;
	}

} // mk::UI