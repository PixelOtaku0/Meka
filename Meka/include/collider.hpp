#pragma once

#include "config.hpp"

namespace MK {

	struct Rect {
		vec2 pos = {};
		vec2 size = {};

		Rect() = default;
		Rect(const vec2& _pos, const vec2& _size);
		Rect(f32 x, f32 y, f32 w, f32 h);
	};

} // MK