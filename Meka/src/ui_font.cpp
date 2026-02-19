#include <ui/ui_font.hpp>
#include <ft2build.h>
#include FT_FREETYPE_H
#include <glad/glad.h>

constexpr i32 TEX_SIZE = 512;


namespace MK::UI {

	bool Font::load(const str& filePath, i32 fontSize) {

		// Initialize FreeType. TODO: Find a better way to do this, I doubt initializing and deleting a FT_Library is cheap!
		FT_Library ft;
		if (FT_Init_FreeType(&ft)) {
			std::cout << "\033[31mFailed to initialize FreeType!\033[0m\n";
			return false;
		}

		// Load the font face.
		FT_Face face;
		if (FT_New_Face(ft, filePath.c_str(), 0, &face)) {
			std::cout << "\033[31mFailed to load font!\033[0m\n";

			// Uninitialize FreeType.
			FT_Done_FreeType(ft);
			return false;
		}

		// Set the pixel sizes we'll be loading.
		FT_Set_Pixel_Sizes(face, 0, fontSize);
		this->m_lineHeight = (face->size && face->size->metrics.height) ? face->size && face->size->metrics.height >> 6 : fontSize;

		// Texture generation data.
		i32 padding = 4;
		i32 cursorX = padding;
		i32 cursorY = padding;
		i32 rowHeight = 0;

		u8 texBuffer[TEX_SIZE * TEX_SIZE] = {};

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
			g.advance = face->glyph->advance.x;

			// Compute UVs
			g.uv0.x = (f32)cursorX / (f32)TEX_SIZE;
			g.uv0.y = (f32)cursorY / (f32)TEX_SIZE;
			g.uv1.x = (f32)(cursorX + g.size.x) / (f32)TEX_SIZE;
			g.uv1.y = (f32)(cursorY + g.size.y) / (f32)TEX_SIZE;

			// Check if we can fit another glyph in the atlas.
			if ((cursorX + g.size.x + padding) > TEX_SIZE) {
				cursorX = padding;
				cursorY += rowHeight + padding;
				rowHeight = 0;

				if ((cursorY + g.size.y + padding) > TEX_SIZE) {

					// There's no more space in the font atlas.
					// Uninitialize Face and FreeType.
					FT_Done_Face(face);
					FT_Done_FreeType(ft);
					return false;
				}
			}

			// Copy Glyph bitmap into Texture Buffer at cursorX, cursorY
			for (i32 y = 0; y < (i32)g.size.y; y++) {
				for (i32 x = 0; x < (i32)g.size.x; x++) {

					// copy the data from the glyph onto the texture buffer.
					// NB: The FreeType glyph's bitmap uses 'x + pitch * y' instead of the usual 'x + w * y' for indexing.
					texBuffer[(cursorX + x) + TEX_SIZE * (cursorY + y)] = face->glyph->bitmap.buffer[x + abs(face->glyph->bitmap.pitch) * y];
				}
			}

			// Update cursor.
			cursorX += g.size.x + padding;
			rowHeight = std::max(rowHeight, (i32)g.size.y);

			// Add the glyph into the glyph map.
			m_glyphs[c] = g;
		}

		// Create texture
		// TODO: Implement a TexConfig thingy to specify texture wrap, and all that other texture stuff.
		TexConfig cfg = {};
		cfg.MIN_FILTER = GL_LINEAR;
		cfg.MAX_FILTER = GL_LINEAR;
		m_atlas = createTexture(TEX_SIZE, TEX_SIZE, 1, cfg);
		setTextureData(m_atlas, texBuffer);

		// On success, unload FreeType stuff and return true.
		FT_Done_Face(face);
		FT_Done_FreeType(ft);
		return true;
	}

	void Font::del() {
		freeTexture(m_atlas);
	}

	Ref<Texture> Font::getAtlasTexture() {
		return m_atlas;
	}
	Glyph Font::getGlyph(char character) {
		if (m_glyphs.find(character) != m_glyphs.end()) return m_glyphs[character];
		return {};
	}
	f32 Font::getLineHeight() const {
		return m_lineHeight;
	}

} // MK::UI