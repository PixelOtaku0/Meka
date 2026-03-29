#pragma once

#include "config.hpp"
#include "asset_base.hpp"

namespace MK {

	// font loading configuration struct.
	struct FontLoadConfig {
		str fontPath = "";					// the path to the font.
		i32 fontSize = 18;					// the font face size.
		i32 atlasSize = 256;				// the size in pixels of the texture (width and height, so it is a square).
	};

	// a structure containing spatial data of a single character within the font atlas.
	struct Glyph {
		vec2 size = { 1.0f, 1.0f };
		vec2 bearing = { 1.0f, 1.0f };
		vec2 uv0 = { 0.0f, 0.0f };
		vec2 uv1 = { 0.0f, 0.0f };
		float advance = 1.0f;
	};

	// a font.
	class Font : public Asset {
	public:
		Font() = default;

		// load a font from disk.
		static Ref<Font> Load(str name, const FontLoadConfig& loadConfig);

		AssetHandle getAtlasHandle() const;		// get the handle to the font atlas image.
		Glyph getGlyph(char character);		// get a glyph for a certain character.
		f32 getLineHeight() const;			// get the line height for this particular font.

	private:
		f32 lineHeight;
		AssetHandle atlasHandle;
		std::unordered_map<char, Glyph> glyphs;
	};

} // MK::UI