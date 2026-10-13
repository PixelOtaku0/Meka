
#include <stdio.h>

#include <systems/physicsManager.hpp>
#include <systems/renderer.hpp>
#include <systems/input.hpp>
#include <utils.hpp>


namespace mk {

	static constexpr Real physicsTimeStep = 0.016_r;	// TODO: I might wanna change this at some point in time

	// ==================== TRACE/ASSERT FUNCTIONS ====================

	static void TraceImpl(const char* fmt, ...) {

		// va_list list;
		// va_start(list, fmt);
		// char buffer[1024];
		// vsnprintf(buffer, sizeof(buffer), fmt, list);
		// va_end(list);
		// 
		// MK_INFO("{}", buffer);
	}

#ifdef JPH_ENABLE_ASSERTS
	static bool AssertFailedImpl(const char* expr, const char* msg, const char* file, uint line) {
		MK_ERROR("Physics", "{}:{}: ({}) {}", file, line, expr, (msg != nullptr ? msg : ""));
		return true;
	};
#endif // JPH_ENABLE_ASSERTS


	// ==================== ==================== ==================== ==================== ====================

	bool ObjectLayerPairFilterImpl::ShouldCollide(ObjectLayer inObject1, ObjectLayer inObject2) const {
		switch (inObject1) {
		case Layers::NON_MOVING:    return inObject2 == Layers::MOVING; // Non moving only collides with moving
		case Layers::MOVING:        return true; // Moving collides with everything
		default:                    JPH_ASSERT(false);
		}
		return false;
	}

	// ==================== ==================== ==================== ==================== ====================

	BPLayerInterfaceImpl::BPLayerInterfaceImpl() {

		// Create a mapping table from object to broad phase layer
		mObjectToBroadPhase[Layers::NON_MOVING] = BroadPhaseLayers::NON_MOVING;
		mObjectToBroadPhase[Layers::MOVING] = BroadPhaseLayers::MOVING;
	}
	uint BPLayerInterfaceImpl::GetNumBroadPhaseLayers() const {

		return BroadPhaseLayers::NUM_LAYERS;
	}
	BroadPhaseLayer	BPLayerInterfaceImpl::GetBroadPhaseLayer(ObjectLayer inLayer) const {
		JPH_ASSERT(inLayer < Layers::NUM_LAYERS);
		return mObjectToBroadPhase[inLayer];
	}
#if defined(JPH_EXTERNAL_PROFILE) || defined(JPH_PROFILE_ENABLED)
	const char* BPLayerInterfaceImpl::GetBroadPhaseLayerName(BroadPhaseLayer inLayer) const {
		switch ((BroadPhaseLayer::Type)inLayer) {
		case (BroadPhaseLayer::Type)BroadPhaseLayers::NON_MOVING:	return "NON_MOVING";
		case (BroadPhaseLayer::Type)BroadPhaseLayers::MOVING:		return "MOVING";
		default:													JPH_ASSERT(false); return "INVALID";
		}
	}
#endif // JPH_EXTERNAL_PROFILE || JPH_PROFILE_ENABLED

	// ==================== ==================== ==================== ==================== ====================

	bool ObjectVsBroadPhaseLayerFilterImpl::ShouldCollide(ObjectLayer inLayer1, BroadPhaseLayer inLayer2) const {
		switch (inLayer1) {
		case Layers::NON_MOVING:        return inLayer2 == BroadPhaseLayers::MOVING;
		case Layers::MOVING:            return true;
		default:                        JPH_ASSERT(false);
		}
		return false;
	}

	// ==================== ==================== ==================== ==================== ====================

	ValidateResult ContactListenerImpl::OnContactValidate(const Body& inBody1, const Body& inBody2, RVec3Arg inBaseOffset, const CollideShapeResult& inCollisionResult) {
		// MK_INFO("Contact validate callback");
		return ValidateResult::AcceptAllContactsForThisBodyPair;	// Allows you to ignore a contact before it is created (using layers to not make objects collide is cheaper!)
	}
	void ContactListenerImpl::OnContactAdded(const Body& inBody1, const Body& inBody2, const ContactManifold& inManifold, ContactSettings& ioSettings) {
		// MK_INFO("A contact was added");
	}
	void ContactListenerImpl::OnContactPersisted(const Body& inBody1, const Body& inBody2, const ContactManifold& inManifold, ContactSettings& ioSettings) {
		// MK_INFO("A contact was persisted");
	}
	void ContactListenerImpl::OnContactRemoved(const SubShapeIDPair& inSubShapePair) {
		// MK_INFO("A contact was removed");
	}

	// ==================== ==================== ==================== ==================== ====================

	void BodyActivationListenerImpl::OnBodyActivated(const BodyID& inBodyID, uint64 inBodyUserData) {
		// MK_INFO("A body got activated");
	}
	void BodyActivationListenerImpl::OnBodyDeactivated(const BodyID& inBodyID, uint64 inBodyUserData) {
		// MK_INFO("A body went to sleep");
	}

	// ==================== ==================== ==================== ==================== ====================

	DebugRendererImpl::DebugRendererImpl() {
		Initialize();
	}
	void DebugRendererImpl::DrawLine(JPH::RVec3Arg inFrom, JPH::RVec3Arg inTo, JPH::ColorArg inColor) {

		// get the vertex positions
		vec3 v1 = vec3(inFrom.GetX(), inFrom.GetY(), inFrom.GetZ());
		vec3 v2 = vec3(inTo.GetX(), inTo.GetY(), inTo.GetZ());

		// get the color
		Vec4 jc = inColor.ToVec4();
		vec3 col = vec3(jc.GetX(), jc.GetY(), jc.GetZ());

		// draw the line
		Renderer::drawLine(v1, v2, col);
	}
	void DebugRendererImpl::DrawTriangle(JPH::RVec3Arg inV1, JPH::RVec3Arg inV2, JPH::RVec3Arg inV3, JPH::ColorArg inColor, ECastShadow inCastShadow) {

		// get the vertex positions
		vec3 v1 = vec3(inV1.GetX(), inV1.GetY(), inV1.GetZ());
		vec3 v2 = vec3(inV2.GetX(), inV2.GetY(), inV2.GetZ());
		vec3 v3 = vec3(inV3.GetX(), inV3.GetY(), inV3.GetZ());

		// get the color
		Vec4 jc = inColor.ToVec4();
		vec3 col = vec3(jc.GetX(), jc.GetY(), jc.GetZ());

		// draw the triangle
		Renderer::drawLine(v1, v2, col);
		Renderer::drawLine(v2, v3, col);
		Renderer::drawLine(v3, v1, col);
	}
	void DebugRendererImpl::DrawText3D(JPH::RVec3Arg inPosition, const string_view& inString, JPH::ColorArg inColor, float inHeight) {
		// ...
	}

	// ==================== ==================== ==================== ==================== ====================



	PhysicsWorld::PhysicsWorld() {

		// initialize physics system
		physics_system.Init(
			cMaxBodies,
			cNumBodyMutexes,
			cMaxBodyPairs,
			cMaxContactConstraints,
			broad_phase_layer_interface,
			object_vs_broadphase_layer_filter,
			object_vs_object_layer_filter
		);
		physics_system.SetBodyActivationListener(&body_activation_listener);
		physics_system.SetContactListener(&contact_listener);

		/*
		// create box body
		BodyCreationSettings floor_settings(new BoxShape(Vec3(10.0f, 0.5f, 10.0f)), RVec3(0.0_r, -1.0_r, 0.0_r), Quat::sIdentity(), EMotionType::Static, Layers::NON_MOVING);
		floor_id = body_interface.CreateAndAddBody(floor_settings, EActivation::DontActivate);

		// create sphere body
		BodyCreationSettings sphere_settings(new SphereShape(1.0f), RVec3(0.0_r, 10.0_r, 0.0_r), Quat::sIdentity(), EMotionType::Dynamic, Layers::MOVING);
		sphere_id = body_interface.CreateAndAddBody(sphere_settings, EActivation::Activate);

		body_interface.AddLinearVelocity(sphere_id, Vec3(0.0_r, 2.0_r, 0.0_r));

		
		*/

	}
	PhysicsWorld::~PhysicsWorld() {
		/*
		BodyInterface &body_interface = physics_system.GetBodyInterface();

		body_interface.RemoveBody(sphere_id);
		body_interface.DestroyBody(sphere_id);

		body_interface.RemoveBody(floor_id);
		body_interface.DestroyBody(floor_id);
		*/
	}


	// Initialize the global renderer instance.
	PhysicsManager* PhysicsManager::m_instance = nullptr;

	PhysicsManager::PhysicsManager() {}

	void PhysicsManager::Init() {
		if (m_instance) return;

		m_instance = new PhysicsManager();

		// Initialize Jolt
		RegisterDefaultAllocator();
		Trace = TraceImpl;
		JPH_IF_ENABLE_ASSERTS(AssertFailed = AssertFailedImpl;)

			Factory::sInstance = new Factory();
		RegisterTypes();

		m_instance->m_physicsWorld = MakeScoped<PhysicsWorld>();
		m_instance->m_debugRenderer = MakeScoped<DebugRendererImpl>();
	}

	void PhysicsManager::Shutdown() {
		if (!m_instance) return;

		m_instance->m_physicsWorld = nullptr;

		// Uninitialize Jolt
		UnregisterTypes();
		delete Factory::sInstance;
		Factory::sInstance = nullptr;

		delete m_instance;
		m_instance = nullptr;
	}

	BodyInterface& PhysicsManager::getBodyInterface() {
		ASSERT((m_instance != nullptr), "Err");
		return m_instance->m_physicsWorld->physics_system.GetBodyInterface();
	}

	void PhysicsManager::createCollider(Entity e) {
		if (!m_instance) return;

		auto& bodyInterface = getBodyInterface();

		// early return if the entity does not have a ColliderComponent. TODO: find a better way to do this
		if (!e.HasComponent<ColliderComponent>()) return;

		// get the necessary components
		auto& transform = e.GetComponent<TransformComponent>();
		auto& collider = e.GetComponent<ColliderComponent>();

		// create the shape
		ShapeSettings::ShapeResult result = {};

		if (collider.shape == ColliderComponent::CollisionShape::SPHERE) {
			SphereShapeSettings settings = SphereShapeSettings(collider.radius);
			result = settings.Create();

		}
		else if (collider.shape == ColliderComponent::CollisionShape::BOX) {
			Vec3 joltHalfExtents = { collider.halfExtents.x, collider.halfExtents.y, collider.halfExtents.z };
			BoxShapeSettings settings = BoxShapeSettings(joltHalfExtents);
			result = settings.Create();

		}
		else if (collider.shape == ColliderComponent::CollisionShape::CAPSULE) {
			CapsuleShapeSettings settings = CapsuleShapeSettings(collider.halfHeight, collider.radius);
			result = settings.Create();

		}
		else if (collider.shape == ColliderComponent::CollisionShape::CYLINDER) {
			CylinderShapeSettings settings = CylinderShapeSettings(collider.halfHeight, collider.radius);
			result = settings.Create();

		}

		// perform error checks
		if (!result.IsValid()) {
			if (result.HasError()) {
				auto& err = result.GetError();
				MK_ERROR("Physics", "{}", err);
			}
			ASSERT(0, "Physics Err");
		}

		// assign shape since it was modified;
		collider.collider = result.Get();

		RigidBodyComponent* rigidBody = e.TryGetComponent<RigidBodyComponent>();
		if (rigidBody) {
			if (!rigidBody->bodyID.IsInvalid()) {
				BodyInterface& bodyInterface = PhysicsManager::getBodyInterface();
				bodyInterface.SetShape(rigidBody->bodyID, collider.collider, true, EActivation::Activate);
			}
		}
	}
	void PhysicsManager::createBody(Entity e) {
		if (!m_instance) return;

		// early return if the entity does not have a RigidBodyComponent or a ColliderComponent. TODO: find a better way to do this
		if (!e.HasComponent<RigidBodyComponent>() || !e.HasComponent<ColliderComponent>()) return;

		// get the necessary components
		auto& transform = e.GetComponent<TransformComponent>();
		auto& rigidBody = e.GetComponent<RigidBodyComponent>();
		auto& collider = e.GetComponent<ColliderComponent>();

		// create the body
		BodyCreationSettings settings = BodyCreationSettings(
			collider.collider,
			Vec3(transform.position.x, transform.position.y, transform.position.z),
			Quat(transform.orientation.x, transform.orientation.y, transform.orientation.z, transform.orientation.w),
			(rigidBody.motionType == RigidBodyComponent::MotionType::DYNAMIC) ? JPH::EMotionType::Dynamic : JPH::EMotionType::Static,
			(rigidBody.motionType == RigidBodyComponent::MotionType::DYNAMIC) ? Layers::MOVING : Layers::NON_MOVING
		);

		settings.mFriction = rigidBody.friction;
		settings.mRestitution = rigidBody.restitution;

		// Create the body then add it to the physics system. TODO: do a bit of error handling here
		BodyInterface& bodyInterface = getBodyInterface();
		Body* body = bodyInterface.CreateBody(settings);

		ASSERT((body != nullptr), "Failed to create body");

		rigidBody.bodyID = body->GetID();
		bodyInterface.AddBody(rigidBody.bodyID, EActivation::Activate);

		// optimize broad phase (optimize the bhv trees in the Jolt thingy)
		m_instance->m_bodyDeltaCount += 1;
		if (m_instance->m_bodyDeltaCount >= 32u) {
			m_instance->m_bodyDeltaCount = 0u;

			m_instance->m_physicsWorld->physics_system.OptimizeBroadPhase();
		}

	}
	void PhysicsManager::destroyBody(BodyID id) {
		if (!m_instance) return;

		// remove the ID from the 
		BodyInterface& bodyInterface = getBodyInterface();
		bodyInterface.RemoveBody(id);
		bodyInterface.DestroyBody(id);
	}
	void PhysicsManager::update(Ref<Scene> scene, f32 dt) {
		if (!m_instance) return;

		BodyInterface& bodyInterface = getBodyInterface();

		// increment the accumulator by delta time
		m_instance->m_accumulator += dt;

		// update the phyiscs world a certain number of times with a fixed time step. since the physics and the rest of the game work at different rates, this is necessary to synchronize them
		while (m_instance->m_accumulator >= physicsTimeStep) {
			m_instance->m_physicsWorld->physics_system.Update(physicsTimeStep, 1, &m_instance->m_physicsWorld->temp_allocator, &m_instance->m_physicsWorld->job_system);
			m_instance->m_accumulator -= physicsTimeStep;
		}

		// sync the entities in the scene
		for (auto [id, rigidBody, transform] : scene->get().view<RigidBodyComponent, TransformComponent>().each()) {

			// get the transform from the body
			Vec3 position = bodyInterface.GetPosition(rigidBody.bodyID);
			Quat orientation = bodyInterface.GetRotation(rigidBody.bodyID);

			// set the entities transform
			transform.position = vec3(position.GetX(), position.GetY(), position.GetZ());
			transform.orientation = quat(orientation.GetW(), orientation.GetX(), orientation.GetY(), orientation.GetZ());

		}

		// ...
		m_instance->m_bodyDeltaCount = (m_instance->m_bodyDeltaCount == 0u) ? m_instance->m_bodyDeltaCount : (m_instance->m_bodyDeltaCount - 1u);
	}
	void PhysicsManager::drawBodies() {
		if (!m_instance) return;

		BodyManager::DrawSettings settings = {};
		settings.mDrawShape = true;
		settings.mDrawShapeWireframe = true;

		m_instance->m_physicsWorld->physics_system.DrawBodies(settings, m_instance->m_debugRenderer.get());
	}

} // mk