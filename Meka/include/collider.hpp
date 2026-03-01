#pragma once

#include "config.hpp"

namespace MK {

	struct Rect {
		vec2 pos = { 0.0f, 0.0f };
		vec2 size = { 1.0f, 1.0f };

		Rect() = default;
		Rect(const vec2& _pos, const vec2& _size);
		Rect(f32 x, f32 y, f32 w, f32 h);
	};

} // MK