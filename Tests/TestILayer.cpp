#include "TestLayer.hpp"

#include <reactphysics3d/reactphysics3d.h>

static f32 FPS = 60.0f;

namespace MK {


	void TestLayer::OnAttach() {

		/*
		rp3d::PhysicsCommon pc;

		rp3d::PhysicsWorld* world = pc.createPhysicsWorld();

		rp3d::Vector3 position(0, 20, 0);
		rp3d::Quaternion orientation = rp3d::Quaternion::identity();
		rp3d::Transform transform(position, orientation);
		rp3d::RigidBody* body = world->createRigidBody(transform);

		body->setMass((rp3d::decimal)20);

		const rp3d::decimal ts = 1.0f / 60.0f;

		for (i32 i = 0; i < 60; i++) {
			world->update(ts);

			const rp3d::Transform& transform = body->getTransform();
			const rp3d::Vector3& position = transform.getPosition();

			std::cout << "Body Position: (" << position.x << ", " << position.y << ", " << position.z << ")\n";
		}
		*/

	}
	void TestLayer::OnDetach() {

	}
	void TestLayer::OnUpdate(f32 dt) {



		glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT);

	}
	void TestLayer::OnUIRender(UI::UIContext& ui) {
		MakeScopedTimer;

		vec2 mpos = Input::GetMousePos();
		UI::Widget::Style s = {};
		s.color = { 1.0f, 0.0, 0.0, 1.0 };
		s.rounding = 12.0f;
		ui.quad({ mpos.x, mpos.y, 512.0f, 512.0f }, s);

	}

} // MK