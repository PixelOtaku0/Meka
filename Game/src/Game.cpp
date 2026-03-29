#include <Game.hpp>
#include <model.hpp>
#include <scripts.hpp>


// Perf checker stuff
constexpr i32 FPS_logCnt = 32;
static f32 FPS = 60.0f;
static i32 FPS_logSize = 0;
static f32 FPSs[FPS_logCnt] = { 0.0f };


namespace MK {

	void GameLayer::OnAttach() {

		// initialize stuff
		scene = MakeRef<Scene>();
		scene->Init();
		camController.init();

		// Get Handles
		font0 = AssetManager::getHandle("font0");
		model0 = AssetManager::getHandle("model0");
		model1 = AssetManager::getHandle("model1");


		// create entities
		{
			auto ball = scene->creatEntity();

			auto& camera = ball.AddComponent<CameraComponent>();
			camera.is_primary = false;
			camera.is_movable = false;
			camera.is_rotatable = true;

			camera.cam = {};
			camera.cam.asp = 1280.0f / 720.0f;
			camera.cam.fov = PI / 3.0;
			camera.cam.near_clip = 0.1f;
			camera.cam.far_clip = 1000.0f;
			camera.cam.delta = true;

			auto& position = ball.AddComponent<TransformComponent>().position = { 0.0f, 10.0f, 0.0f };

			auto& model = ball.AddComponent<MeshComponent>().handle = model0;

			auto& body = ball.AddComponent<RigidBodyComponent>().body;
			rp3d::Transform transform = rp3d::Transform(rp3d::Vector3(position.x, position.y, position.z), rp3d::Quaternion::identity());
			body = scene->physicsWorld->createRigidBody(transform);

			auto& collider = ball.AddComponent<ColliderComponent>().collider;
			collider = scene->physicsCommon.createSphereShape(1.0f);
			body->addCollider(collider, rp3d::Transform(rp3d::Vector3(0.0f, 0.0f, 0.0f), rp3d::Quaternion::identity()));
		}
		{
			auto plane = scene->creatEntity();
			auto& pp = plane.AddComponent<TransformComponent>().position = { 0.0f, 0.0f, 0.0f };
			auto& pm = plane.AddComponent<MeshComponent>().handle = model1;

			auto& pb = plane.AddComponent<RigidBodyComponent>().body;
			rp3d::Transform transform = rp3d::Transform(rp3d::Vector3(pp.x, pp.y, pp.z), rp3d::Quaternion::identity());
			pb = scene->physicsWorld->createRigidBody(transform);
			pb->setType(rp3d::BodyType::STATIC);
			pb->setMass(5.0f);

			auto& pc = plane.AddComponent<ColliderComponent>().collider;
			pc = scene->physicsCommon.createBoxShape({ 10.0f, 0.5f, 10.0f });
			pb->addCollider(pc, rp3d::Transform(rp3d::Vector3(0.0f, 0.0f, 0.0f), rp3d::Quaternion::identity()));

		}
		{
			auto sun = scene->creatEntity();
			auto& l0 = sun.AddComponent<LightComponent>();

			l0.lightVector = { -0.577f, -0.577f, -0.577f, 0.0f };
			l0.ambient = { 0.2f, 0.2f, 0.1f };
			l0.diffuse = { 0.6f, 0.6f, 0.5f };
			l0.specular = { 0.8f, 0.8f, 0.7f };


			auto light1 = scene->creatEntity();
			auto& l1 = light1.AddComponent<LightComponent>();

			l1.lightVector = { -5.0f, 10.0f, -5.0f, 1.0f };
			l1.ambient = { 0.2f, 0.1f, 0.2f };
			l1.diffuse = { 0.4f, 0.3f, 0.4f };
			l1.specular = { 0.5f, 0.4f, 0.5f };
		}

	}
	void GameLayer::OnDetach() {
		scene->Shutdown();
	}
	void GameLayer::OnUpdate(f32 dt) {

		// Update FPS counter
		for (i32 i = FPS_logCnt - 1; i >= 0; i--) {
			FPSs[i + 1] = FPSs[i];
		}
		FPS_logSize = std::clamp(FPS_logSize + 1, 0, FPS_logCnt);
		FPSs[0] = (dt == 0.0f) ? 60.0f : 1.0 / dt;

		FPS = 0.0;
		for (i32 i = 0; i < FPS_logSize; i++) FPS += FPSs[i];
		FPS /= FPS_logSize;


		// Digital Differencial Analysis
		if (Input::IsKeyJustPressed(KEY_J)) {
			vec3 p = camController.getPos();
			terrain.add(p.x, p.y, p.z, selectedBlock);
		}
		if (Input::IsKeyPressed(KEY_O)) {
			auto ht = terrain.traverseGrid(camController.getPos(), camController.getForward(), 16);
			if (ht.hit) {
				ivec3 bp = ht.blockPos + ht.hitNormal;
				terrain.add(bp.x, bp.y, bp.z, selectedBlock);
			}
		}
		if (Input::IsKeyJustPressed(KEY_0)) {
			selectedBlock = BlockType::AIR;
		}
		if (Input::IsKeyJustPressed(KEY_1)) {
			selectedBlock = BlockType::DIRT;
		}
		if (Input::IsKeyJustPressed(KEY_2)) {
			selectedBlock = BlockType::GRASS;
		}
		if (Input::IsKeyJustPressed(KEY_TAB)) {
			TabOpen = !TabOpen;
		}


		// Update camera controller
		camController.OnUpdate(scene, dt);
		terrain.update(camController.getPos());
		scene->OnUpdate(dt);

		// Clear screen.
		glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

		// Draw terrain.
		terrain.draw(camController.getPos(), camController.getProj() * camController.getView());

		// Environment data
		RenderScene environment = {};
		environment.viewPos = camController.getPos();
		environment.view = camController.getView();
		environment.proj = camController.getProj();

		// add all scene lights to environment
		for (auto [entity, light] : scene->get().view<LightComponent>().each()) environment.lights.push_back(light);

		// begin rendering
		renderer.begin(environment);

		for (auto [entity, transform, mesh] : scene->get().view<TransformComponent, MeshComponent>().each()) {
			renderer.submit(mesh.handle, transform);
		}

		// flush renderer
		renderer.end();
	}

	void GameLayer::OnUIRender(UI::UIContext& ui) {


		UI::Widget::Style s = {};
		s.color = { 0.4f, 0.3f, 0.2f, 0.5f };
		s.rounding = 12.0f;

		// Debugging Tab.
		if (TabOpen) {
			ui.overlay({ 16.0f, 16.0f, 320.0f, 680.0f }, s);

			ivec3 pos = ivec3(camController.getPos());

			// Format debug info
			std::stringstream ss;
			ss << "Debug\n";
			ss << "Current FPS: " << (f32)FPS << "\n";
			ss << "Player Pos: (" << pos.x << ", " << pos.y << ", " << pos.z << ")\n";
			ss << "Chunk Count: " << terrain.getChunkCnt() << "\n\n";

			ss << "Entity transforms:\n";
			for (auto [entity, transform] : scene->get().view<TransformComponent>().each()) {

				ss << "Entity: " << (u32)entity << std::endl;
				ss << "Position: [" << transform.position.x << ", " << transform.position.y << ", " << transform.position.z << "]\n";
				ss << "Rotation: [" << transform.rotation.x << ", " << transform.rotation.y << ", " << transform.rotation.z << "]\n";
				ss << "Scale: [" << transform.scale.x << ", " << transform.scale.y << ", " << transform.scale.z << "]\n\n";
			}

			// Draw text
			ui.text(font0, ss.str(), { 4.0f, 4.0f });

			ui.end();
		}

		// Draw the cross-hair in Shift-Lock mode
		if (camController.ShiftLock()) {

			f32 l = 24.0f;							// length
			f32 w = 4.0f;							// width / thickness
			vec2 c = vec2(Window::getSize() / 2);	// center

			// Draw Cross-hair.
			s.color = vec4(1.0f);
			ui.quad({ c.x - (l / 2), c.y - (w / 2), l, w }, {});
			ui.quad({ c.x - (w / 2), c.y - (l / 2), w, l }, {});

		}
	}

} // MK