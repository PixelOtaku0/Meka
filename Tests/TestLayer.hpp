#pragma once

#include <Meka/Meka.hpp>
#include <reactphysics3d/reactphysics3d.h>

namespace MK {

	class TestLayer : public MK::Layer {
	public:
		TestLayer() = default;

		virtual void OnAttach() override;
		virtual void OnDetach() override;
		virtual void OnUpdate(f32 dt) override;
		virtual void OnUIRender(UI::UIContext& ui) override;

		AssetHandle font0 = {};

		// RP3D
		rp3d::PhysicsCommon physicsCommon;
		rp3d::PhysicsWorld* world = nullptr;

		rp3d::RigidBody* body1 = nullptr;
		rp3d::RigidBody* body2 = nullptr;

		rp3d::BoxShape* collider1 = nullptr;
		rp3d::BoxShape* collider2 = nullptr;

		f64 accumulator = 0.0f;

	};

} // ui