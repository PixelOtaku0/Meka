#include <components.hpp>

namespace MK {

	CameraComponent::CameraComponent(const Cam& camera)
		: cam(camera) {}

	TransformComponent::TransformComponent(const vec3& pos, const vec3& rot, const vec3& scale)
		: position(pos), rotation(rot), scale(scale) {}

	LightComponent::LightComponent(f32 q, f32 l, f32 c, vec3 color)
		: quadratic(q), linear(l), constant(c), color(color) {}

	MeshComponent::MeshComponent(const AssetHandle& handle)
		: handle(handle) {}

} // MK