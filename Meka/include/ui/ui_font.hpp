#pragma once

#include "../config.hpp"
#include <texture.hpp>

namespace MK::UI {

	struct Glyph {
		vec2 size = { 1.0f, 1.0f };
		vec2 bearing = { 1.0f, 1.0f };
		vec2 uv0 = { 0.0f, 0.0f };
		vec2 uv1 = { 0.0f, 0.0f };
		float advance = 1.0f;
	};

	class Font {
	public:
		Font() = default;

		bool load(const str& filePath, i32 fontSize);
		void del();

		Ref<Texture> getAtlasTexture();
		Glyph getGlyph(char character);
		f32 getLineHeight() const;

	private:
		Ref<Texture> m_atlas = nullptr;
		std::unordered_map<char, Glyph> m_glyphs;
		f32 m_lineHeight;
	};

} // MK::UI