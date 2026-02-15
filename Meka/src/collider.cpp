#include <collider.hpp>

namespace MK {

	// Rect
	Rect::Rect(const vec2& _pos, const vec2& _size): pos(_pos), size(_size) {}
	Rect::Rect(f32 x, f32 y, f32 w, f32 h): pos(x, y), size(w, h) {}

} // MK