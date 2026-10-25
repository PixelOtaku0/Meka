
#include <stdio.h>

#include <systems/physicsManager.hpp>
#include <systems/renderer.hpp>
#include <systems/input.hpp>
#include <utils.hpp>


namespace mk {

	// ========================================================================================================	//
	//                                               STATIC DATA                                                //
	// ======================================================================================================== //

	namespace {

		static constexpr Real physicsTimeStep = 0.016_r;		// The fixed time-step used to update the physics world (60Hz)
		static constexpr u64 maxBodyDeltaCount = 32U;			// The number of bodies to be added before we optimize Jolt's BVH Trees

		// The physics manager's static state
		struct State {

			b8 initialized = false;								// has the physics manager been initialized???

			u32 bodyDeltaCount = 0u;							// the number of bodies that has been added since the last time the broad phase was updated
			f32 accumulator = 0.0f;								// physics updates are done with a fixed time-step while the the value in the accumulator is greater that the time-step

			Scoped<PhysicsWorld> physicsWorld = nullptr;		// a pointer to the physics world
			Scoped<DebugRendererImpl> debugRenderer = nullptr;	// a pointer to the debug renderer

		};

		// Returns the physics manager's static state
		State& state() {
			static State s;
			return s;
		}

		// Is the physics manager initialized???
		bool initialized() {
			return state().initialized;
		}

		// The Jolt Trace Callback
		static void TraceCallback(const char* fmt, ...) {

			// TODO: Find out which file 'va_start(...)' and 'va_end(...)'

			// va_list list;
			// va_start(list, fmt);
			// char buffer[1024];
			// vsnprintf(buffer, sizeof(buffer), fmt, list);
			// va_end(list);

			// MK_INFO("Physics", "{}", buffer);
		}

	#ifdef JPH_ENABLE_ASSERTS

		// The Jolt Assert Callback
		static bool AssertCallback(const char* expr, const char* msg, const char* file, uint line) {
			MK_ERROR("Physics", "{}:{}: ({}) {}", file, line, expr, (msg != nullptr ? msg : ""));
			return true;
		};

	#endif // JPH_ENABLE_ASSERTS
	}

	// ========================================================================================================	//
	//                                            PHYSICS MANAGER STUFF                                         //
	// ======================================================================================================== //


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
	}
	PhysicsWorld::~PhysicsWorld() {

	}

	// ==================== ==================== ==================== ==================== ====================

	void PhysicsManager::Init() {
		if (initialized()) return;
		auto& s = state();
		s.initialized = true;

		// Initialize Jolt
		RegisterDefaultAllocator();
		Trace = TraceCallback;
		JPH_IF_ENABLE_ASSERTS(AssertFailed = AssertCallback;)

		Factory::sInstance = new Factory();
		RegisterTypes();

		// Create the PhysicsWorld and DebugRenderer
		s.physicsWorld = MakeScoped<PhysicsWorld>();
		s.debugRenderer = MakeScoped<DebugRendererImpl>();
	}

	void PhysicsManager::Shutdown() {
		if (!initialized()) return;
		auto& s = state();
		s.initialized = false;

		// Destroy physics world
		s.debugRenderer = nullptr;
		s.physicsWorld = nullptr;

		// Uninitialize Jolt
		UnregisterTypes();
		delete Factory::sInstance;
		Factory::sInstance = nullptr;
	}

	BodyInterface& PhysicsManager::getBodyInterface() {
		MK_ASSERT((initialized()), "Physics", "The PhysicsManager was not initialized!");
		return state().physicsWorld->physics_system.GetBodyInterface();
	}

	void PhysicsManager::createCollider(Entity e) {
		if (!initialized()) return;
		auto& s = state();

		// get the BodyInterface
		auto& bodyInterface = getBodyInterface();

		// early return if the entity does not have a ColliderComponent
		if (!e.HasComponent<ColliderComponent>()) {
			MK_WARN("Physics", "The entity MUST have a 'ColliderComponent' before we create a Collider for it");
			return;
		}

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
			MK_ASSERT(0, "Physics", "Failed to create a Collider");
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
		if (!initialized()) return;
		auto& s = state();

		// early return if the entity does not have a RigidBodyComponent or a ColliderComponent
		if (!e.HasComponent<RigidBodyComponent>() || !e.HasComponent<ColliderComponent>()) {
			MK_WARN("Physics", "The entity MUST have a 'ColliderComponent' and a 'RigidBodyComponent' before we give it a Body");
			return;
		}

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

		MK_ASSERT((body != nullptr), "Physics", "Failed to create Body");

		rigidBody.bodyID = body->GetID();
		bodyInterface.AddBody(rigidBody.bodyID, EActivation::Activate);

		// optimize broad phase (optimize the bhv trees in the Jolt thingy)
		if (++s.bodyDeltaCount >= maxBodyDeltaCount) {
			MK_TRACE("Physics", "Optimizing BVH Trees");
			s.bodyDeltaCount = 0u;
			s.physicsWorld->physics_system.OptimizeBroadPhase();	// TODO: do some more research on this
		}

	}
	void PhysicsManager::destroyBody(BodyID id) {
		if (!initialized()) return;
		auto& s = state();

		// remove the ID from the 
		BodyInterface& bodyInterface = getBodyInterface();
		bodyInterface.RemoveBody(id);
		bodyInterface.DestroyBody(id);
	}
	void PhysicsManager::update(Ref<Scene> scene, f32 dt) {
		if (!initialized()) return;
		auto& s = state();

		BodyInterface& bodyInterface = getBodyInterface();

		// increment the accumulator by delta time
		s.accumulator += dt;

		// update the phyiscs world a certain number of times with a fixed time step, since the physics and the rest of the game work at different rates.
		while (s.accumulator >= physicsTimeStep) {
			s.physicsWorld->physics_system.Update(physicsTimeStep, 1, &s.physicsWorld->temp_allocator, &s.physicsWorld->job_system);
			s.accumulator -= physicsTimeStep;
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
	}
	void PhysicsManager::drawBodies() {
		if (!initialized()) return;
		auto& s = state();

		// Configure what needs to be drawn
		BodyManager::DrawSettings settings = {};
		settings.mDrawShape = true;
		settings.mDrawShapeWireframe = true;

		// Draw the Bodies
		s.physicsWorld->physics_system.DrawBodies(settings, s.debugRenderer.get());
	}

} // mk