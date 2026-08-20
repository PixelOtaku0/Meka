#include <components.hpp>

namespace mk {
	
	void CameraComponent::Recalculate() {
		m_projection = glm::perspective(fov, asp, near_clip, far_clip);
		delta = false;
	}
	mat4 CameraComponent::GetProj() {
		if (delta) Recalculate();
		return m_projection;
	}


	TagComponent::TagComponent(const str& tag)
		: tag(tag) {}

	TransformComponent::TransformComponent(const vec3& pos, const quat& orientation, const vec3& scale)
		: position(pos), orientation(orientation), scale(scale) {}

	ModelComponent::ModelComponent(const AssetHandle& handle)
		: handle(handle) {}

} // mk