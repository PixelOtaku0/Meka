#include <camera.hpp>

namespace MK {

	void Cam::Recalculate() {
		m_projection = glm::perspective(fov, asp, near_clip, far_clip);
		delta = false;
	}

	mat4 Cam::GetProj() {
		if (delta) Recalculate();
		return m_projection;
	}

} // Mk