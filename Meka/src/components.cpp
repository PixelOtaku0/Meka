#include <components.hpp>
#include <utils.hpp>

namespace mk {
	
	void CameraComponent::Recalculate() {
		m_projection = (is_ortho) ? glm::ortho(-0.5f * zoom * asp, 0.5f * zoom * asp, 0.5f * zoom, -0.5f * zoom) : glm::perspective(fov, asp, near_clip, far_clip);
		delta = false;
	}
	mat4 CameraComponent::GetProj() {
		if (delta) Recalculate();
		return m_projection;
	}

	RigidBodyComponent::RigidBodyComponent() {

	}
	RigidBodyComponent::~RigidBodyComponent() {
		if (!bodyID.IsInvalid()) {
			PhysicsManager::destroyBody(bodyID);
			bodyID = {};
		}
	}

} // mk