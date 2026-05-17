#include <components.hpp>

namespace MK {

	CameraComponent::CameraComponent(const Cam& camera)
		: cam(camera) {}

	TagComponent::TagComponent(const str& tag)
		: tag(tag) {}

	TransformComponent::TransformComponent(const vec3& pos, const quat& orientation, const vec3& scale)
		: position(pos), orientation(orientation), scale(scale) {}

	MeshComponent::MeshComponent(const AssetHandle& handle)
		: handle(handle) {}

} // MK