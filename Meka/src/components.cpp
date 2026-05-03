#include <components.hpp>

namespace MK {

	CameraComponent::CameraComponent(const Cam& camera)
		: cam(camera) {}

	TagComponent::TagComponent(const str& tag)
		: tag(tag) {}

	TransformComponent::TransformComponent(const vec3& pos, const vec3& rot, const vec3& scale)
		: position(pos), rotation(rot), scale(scale) {}

	MeshComponent::MeshComponent(const AssetHandle& handle)
		: handle(handle) {}

} // MK