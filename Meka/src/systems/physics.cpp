#include <systems/physics.hpp>
#include <systems/renderer.hpp>
#include <utils.hpp>


namespace mk {

	// ==================== TRACE/ASSERT FUNCTIONS ====================

	static void TraceImpl(const char* fmt, ...) {

		va_list list;
		va_start(list, fmt);
		char buffer[1024];
		vsnprintf(buffer, sizeof(buffer), fmt, list);
		va_end(list);
		
		println("{}", buffer);
	}

	#ifdef JPH_ENABLE_ASSERTS
	static bool AssertFailedImpl(const char *expr, const char *msg, const char *file, uint line) {
		println("{}:{}: ({}) {}", file, line, expr, (msg != nullptr ? msg : ""));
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

	ValidateResult ContactListenerImpl::OnContactValidate(const Body &inBody1, const Body &inBody2, RVec3Arg inBaseOffset, const CollideShapeResult &inCollisionResult) {
        // println("Contact validate callback");
        return ValidateResult::AcceptAllContactsForThisBodyPair;	// Allows you to ignore a contact before it is created (using layers to not make objects collide is cheaper!)
    }
	void ContactListenerImpl::OnContactAdded(const Body &inBody1, const Body &inBody2, const ContactManifold &inManifold, ContactSettings &ioSettings) {
        // println("A contact was added");
    }
	void ContactListenerImpl::OnContactPersisted(const Body &inBody1, const Body &inBody2, const ContactManifold &inManifold, ContactSettings &ioSettings) {
        // println("A contact was persisted");
    }
	void ContactListenerImpl::OnContactRemoved(const SubShapeIDPair &inSubShapePair) {
        // println("A contact was removed");
    }

	// ==================== ==================== ==================== ==================== ====================

	void BodyActivationListenerImpl::OnBodyActivated(const BodyID &inBodyID, uint64 inBodyUserData) {
        // println("A body got activated");
    }
	void BodyActivationListenerImpl::OnBodyDeactivated(const BodyID &inBodyID, uint64 inBodyUserData) {
        // println("A body went to sleep");
    }

	// ==================== ==================== ==================== ==================== ====================
	
    DebugRendererImpl::DebugRendererImpl() {
		Initialize();
	}
    void DebugRendererImpl::DrawLine(JPH::RVec3Arg inFrom, JPH::RVec3Arg inTo, JPH::ColorArg inColor) {

		vec3 s = vec3( inFrom.GetX(), inFrom.GetY(), inFrom.GetZ() );
		vec3 e = vec3( inTo.GetX(), inTo.GetY(), inTo.GetZ() );

		Vec4 jc = inColor.ToVec4();
		vec3 col = vec3( jc.GetX(), jc.GetY(), jc.GetZ() );

		Renderer::drawLine(s, e, col);
	}
    void DebugRendererImpl::DrawTriangle(JPH::RVec3Arg inV1, JPH::RVec3Arg inV2, JPH::RVec3Arg inV3, JPH::ColorArg inColor, ECastShadow inCastShadow) {
		// ...
	}
    void DebugRendererImpl::DrawText3D(JPH::RVec3Arg inPosition, const string_view &inString, JPH::ColorArg inColor, float inHeight) {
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
		BodyInterface &body_interface = physics_system.GetBodyInterface();

		// create box body
		BodyCreationSettings floor_settings(new BoxShape(Vec3(10.0f, 0.5f, 10.0f)), RVec3(0.0_r, -1.0_r, 0.0_r), Quat::sIdentity(), EMotionType::Static, Layers::NON_MOVING);
		floor_id = body_interface.CreateAndAddBody(floor_settings, EActivation::DontActivate);

		// create sphere body
		BodyCreationSettings sphere_settings(new SphereShape(1.0f), RVec3(0.0_r, 5.0_r, 0.0_r), Quat::sIdentity(), EMotionType::Dynamic, Layers::MOVING);
		sphere_id = body_interface.CreateAndAddBody(sphere_settings, EActivation::Activate);

		body_interface.AddLinearVelocity(sphere_id, Vec3(0.0_r, 2.0_r, 0.0_r));

		physics_system.OptimizeBroadPhase();

		/*
		uint step = 0;
	
		while (body_interface.IsActive(sphere_id)) {
			++step;
	
			// Output current position and velocity of the sphere
			RVec3 position = body_interface.GetCenterOfMassPosition(sphere_id);
			Vec3 velocity = body_interface.GetLinearVelocity(sphere_id);
			
			mk::println("Step {}: Position = ({}, {}, {}), Velocity = ({}, {}, {})", step, position.GetX(), position.GetY(), position.GetZ(), velocity.GetX(), velocity.GetY(), velocity.GetZ());
			
			// If you take larger steps than 1 / 60th of a second you need to do multiple collision steps in order to keep the simulation stable. Do 1 collision step per 1 / 60th of a second (round up).
			const int cCollisionSteps = 1;
			
			// Step the world
			physics_system.Update(0.016_r, cCollisionSteps, &temp_allocator, &job_system);
		}
		*/
		
	}
    PhysicsWorld::~PhysicsWorld() {
		
		BodyInterface &body_interface = physics_system.GetBodyInterface();

		body_interface.RemoveBody(sphere_id);
		body_interface.DestroyBody(sphere_id);

		body_interface.RemoveBody(floor_id);
		body_interface.DestroyBody(floor_id);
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
	
	void PhysicsManager::drawBodies() {
		if (!m_instance) return;

		BodyManager::DrawSettings settings = {};
		settings.mDrawShape = true;
		settings.mDrawBoundingBox = true;

		m_instance->m_physicsWorld->physics_system.DrawBodies(settings, m_instance->m_debugRenderer.get());
	}

} // mk