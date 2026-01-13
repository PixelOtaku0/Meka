#include <Game/Components.hpp>

namespace MK {

	CameraComponent::CameraComponent(const Cam& camera)
		: cam(camera) {}

	TransformComponent::TransformComponent(const vec3& pos, const vec3& rot, const vec3& scale)
		: position(pos), rotation(rot), scale(scale) {}

} // MK