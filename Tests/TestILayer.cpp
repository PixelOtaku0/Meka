#include "TestLayer.hpp"
#include <model.hpp>

#ifndef IS_RP3D_DOUBLE_PRECISION_ENABLED
	#define IS_RP3D_DOUBLE_PRECISION_ENABLED
#endif



namespace MK {

	// Physics simulation frequency
	const rp3d::decimal timeStep = 1.0 / 30.0;

	static vec3 simPos = vec3(0.0f);


	void TestLayer::OnAttach() {

		// get handles.
		font0 = AssetManager::getHandle("font0");

		// Create Physics world
		world = physicsCommon.createPhysicsWorld();

		rp3d::Vector3 p1(0, 480, 0);
		rp3d::Quaternion o1 = rp3d::Quaternion::identity();
		rp3d::Transform t1(p1, o1);
		body1 = world->createRigidBody(t1);
		body1->setType(rp3d::BodyType::DYNAMIC);

		rp3d::Vector3 p2(0, 0, 0);
		rp3d::Quaternion o2 = rp3d::Quaternion::identity();
		rp3d::Transform t2(p2, o2);
		body2 = world->createRigidBody(t2);
		body2->setType(rp3d::BodyType::STATIC);

		// Create Colliders
		collider1 = physicsCommon.createBoxShape({ 4.0, 4.0, 0.5 });
		body1->addCollider(collider1, t1);

		collider2 = physicsCommon.createBoxShape({ 240.0, 4.0, 0.5 });
		body1->addCollider(collider2, t2);



	}
	void TestLayer::OnDetach() {

	}
	void TestLayer::OnUpdate(f32 dt) {

		// Update physics world
		accumulator += dt;
		while (accumulator >= timeStep) {
			world->update(timeStep);
			accumulator -= timeStep;
		}



		glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT);

	}
	void TestLayer::OnUIRender(UI::UIContext& ui) {

		AssetHandle fontAtlasHandle = AssetManager::getFont(font0)->getAtlasHandle();


		UI::Widget::Style panelStyle = {};
		panelStyle.color = { 0.5f, 0.4f, 0.3f, 0.6f };
		panelStyle.rounding = 12.0f;
		ui.overlay({ 0.0, 0.0, 640.0f, 640.0f }, panelStyle);
		ui.image({ 4.0f, 4.0f, 256.0f, 256.0f }, fontAtlasHandle);
		ui.text(font0, "0123456789.\nthe quick brown fox jumped over the lazy dog.\nTHE QUICK BROWN FOX JUMPED OVER THE LAZY DOG.", { 8.0f, 264.0f }, {});
		ui.end();

		
		// Simulate physics
		UI::Widget::Style s = {};
		s.rounding = 8.0f;

		
		// Dynamic Cube
		const rp3d::Transform& b1Transform = body1->getTransform();
		const rp3d::Vector3& b1Pos = b1Transform.getPosition();
		s.color = { 1.0f, 0.0, 0.0, 1.0 };
		ui.quad({ 636.0f + b1Pos.x, 480.0f - b1Pos.y, 8.0f, 8.0f }, s);

		// Static Cube
		const rp3d::Transform& b2Transform = body2->getTransform();
		const rp3d::Vector3& b2Pos = b2Transform.getPosition();
		s.color = { 0.0f, 1.0f, 0.0f, 1.0f };
		ui.quad({ 400.0f + b2Pos.x, 480.0f - b2Pos.y, 480.0f, 8.0f }, s);

	}

} // MK