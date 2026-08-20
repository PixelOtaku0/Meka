#include <Meka/Meka.hpp>
#include <Editor.hpp>

#include <Jolt/Jolt.h>
#include <Jolt/RegisterTypes.h>
#include <Jolt/Core/Factory.h>
#include <Jolt/Core/TempAllocator.h>
#include <Jolt/Core/JobSystemThreadPool.h>
#include <Jolt/Physics/PhysicsSettings.h>
#include <Jolt/Physics/PhysicsSystem.h>
#include <Jolt/Physics/Collision/Shape/BoxShape.h>
#include <Jolt/Physics/Collision/Shape/SphereShape.h>
#include <Jolt/Physics/Body/BodyCreationSettings.h>
#include <Jolt/Physics/Body/BodyActivationListener.h>

#include <thread>

using namespace JPH;
using namespace JPH::literals;


// trace callback
static void TraceImpl(const char* fmt, ...) {

	// Format the message
	va_list list;
	va_start(list, fmt);
	char buffer[1024];
	vsnprintf(buffer, sizeof(buffer), fmt, list);
	va_end(list);

	// Print to the TTY
	mk::println("{}", buffer);
}


#ifdef JPH_ENABLE_ASSERTS

// assert callback
static bool AssertFailedImpl(const char *expr, const char *msg, const char *file, uint line)
{
	// Print to the TTY
	mk::println("{}:{}: ({}) {}", file, line, expr, (msg != nullptr ? msg : ""));

	// Breakpoint
	return true;
};

#endif // JPH_ENABLE_ASSERTS


namespace Layers {
	static constexpr ObjectLayer NON_MOVING = 0;
	static constexpr ObjectLayer MOVING = 1;
	static constexpr ObjectLayer NUM_LAYERS = 2;
} // Layers


// Class that determines if two object layers can collide
class ObjectLayerPairFilterImpl : public ObjectLayerPairFilter {
public:

	virtual bool ShouldCollide(ObjectLayer inObject1, ObjectLayer inObject2) const override {

		switch (inObject1) {
		case Layers::NON_MOVING:		return inObject2 == Layers::MOVING;		// Non moving only collides with moving
		case Layers::MOVING:			return true;							// Moving collides with everything
		default:						JPH_ASSERT(false);
		}

		return false;
	}
};



namespace BroadPhaseLayers {
	static constexpr BroadPhaseLayer NON_MOVING(0);
	static constexpr BroadPhaseLayer MOVING(1);
	static constexpr uint NUM_LAYERS(2);
};	// BroadPhaseLayers

// This defines a mapping between object and broadphase layers.
class BPLayerInterfaceImpl final : public BroadPhaseLayerInterface {
public:
	BPLayerInterfaceImpl() {
		// Create a mapping table from object to broad phase layer
		mObjectToBroadPhase[Layers::NON_MOVING] = BroadPhaseLayers::NON_MOVING;
		mObjectToBroadPhase[Layers::MOVING] = BroadPhaseLayers::MOVING;
	}

	virtual uint GetNumBroadPhaseLayers() const override {
		return BroadPhaseLayers::NUM_LAYERS;
	}

	virtual BroadPhaseLayer	GetBroadPhaseLayer(ObjectLayer inLayer) const override {
		JPH_ASSERT(inLayer < Layers::NUM_LAYERS);
		return mObjectToBroadPhase[inLayer];
	}

#if defined(JPH_EXTERNAL_PROFILE) || defined(JPH_PROFILE_ENABLED)
	virtual const char * GetBroadPhaseLayerName(BroadPhaseLayer inLayer) const override {
		switch ((BroadPhaseLayer::Type)inLayer) {

		case (BroadPhaseLayer::Type)BroadPhaseLayers::NON_MOVING:	return "NON_MOVING";
		case (BroadPhaseLayer::Type)BroadPhaseLayers::MOVING:		return "MOVING";
		default:													JPH_ASSERT(false);

		return "INVALID";
		}
	}
#endif // JPH_EXTERNAL_PROFILE || JPH_PROFILE_ENABLED

private:
	BroadPhaseLayer	mObjectToBroadPhase[Layers::NUM_LAYERS];

};


// Class that determines if an object layer can collide with a broadphase layer
class ObjectVsBroadPhaseLayerFilterImpl : public ObjectVsBroadPhaseLayerFilter {
public:
	virtual bool ShouldCollide(ObjectLayer inLayer1, BroadPhaseLayer inLayer2) const override {

		switch (inLayer1) {
		case Layers::NON_MOVING:	return inLayer2 == BroadPhaseLayers::MOVING;
		case Layers::MOVING:		return true;
		default:					JPH_ASSERT(false);
		}

		return false;
	}
};

// An example contact listener
class MyContactListener : public ContactListener {
public:

	// See: ContactListener
	virtual ValidateResult OnContactValidate(const Body &inBody1, const Body &inBody2, RVec3Arg inBaseOffset, const CollideShapeResult &inCollisionResult) override {
		mk::println("Contact validate callback");
		return ValidateResult::AcceptAllContactsForThisBodyPair;	// Allows you to ignore a contact before it is created (using layers to not make objects collide is cheaper!)
	}

	virtual void OnContactAdded(const Body &inBody1, const Body &inBody2, const ContactManifold &inManifold, ContactSettings &ioSettings) override {
		mk::println("A contact was added");
	}

	virtual void OnContactPersisted(const Body &inBody1, const Body &inBody2, const ContactManifold &inManifold, ContactSettings &ioSettings) override {
		mk::println("A contact was persisted");
	}

	virtual void OnContactRemoved(const SubShapeIDPair &inSubShapePair) override {
		mk::println("A contact was removed");
	}
};


// An example activation listener
class MyBodyActivationListener : public BodyActivationListener {
public:
	virtual void OnBodyActivated(const BodyID &inBodyID, uint64 inBodyUserData) override {
		mk::println("A body got activated");
	}

	virtual void OnBodyDeactivated(const BodyID &inBodyID, uint64 inBodyUserData) override {
		mk::println("A body went to sleep");
	}
};


class Test : public mk::Layer {
public:

	virtual void OnAttach() override {
		
		physics_system.Init(cMaxBodies, cNumBodyMutexes, cMaxBodyPairs, cMaxContactConstraints, broad_phase_layer_interface, object_vs_broadphase_layer_filter, object_vs_object_layer_filter);
		physics_system.SetBodyActivationListener(&body_activation_listener);
		physics_system.SetContactListener(&contact_listener);


		BodyInterface &body_interface = physics_system.GetBodyInterface();
		
		// create box body
		BodyCreationSettings floor_settings(new BoxShape(Vec3(100.0f, 0.0f, 0.0f)), RVec3(0.0_r, -1.0_r, 0.0_r), Quat::sIdentity(), EMotionType::Static, Layers::NON_MOVING);
		floor_id = body_interface.CreateAndAddBody(floor_settings, EActivation::DontActivate);

		// create sphere body
		BodyCreationSettings sphere_settings(new SphereShape(0.5f), RVec3(0.0_r, 2.0_r, 0.0_r), Quat::sIdentity(), EMotionType::Dynamic, Layers::MOVING);
		sphere_id = body_interface.CreateAndAddBody(sphere_settings, EActivation::Activate);

		physics_system.OptimizeBroadPhase();

	};
	virtual void OnDetach() override {
		
		BodyInterface &body_interface = physics_system.GetBodyInterface();

		body_interface.RemoveBody(sphere_id);
		body_interface.DestroyBody(sphere_id);

		body_interface.RemoveBody(floor_id);
		body_interface.DestroyBody(floor_id);
		
	};
	virtual void OnEvent(mk::Event& e) override {
		mk::EventDispatcher d(e);

		d.dispatch<mk::WindowCloseEvent>([](mk::WindowCloseEvent& e) -> bool {
			mk::Application::Terminate();
			return true;
		});
	};
	virtual void OnUpdate(f32 dt) override {

		// Clear default frame buffer attachments.
		glClearColor(0.1f, 0.3f, 0.2f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT);
		

		BodyInterface &body_interface = physics_system.GetBodyInterface();
		
		if (body_interface.IsActive(sphere_id)) {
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

	};
	virtual void OnUIRender() override {

	};

private:
	TempAllocatorImpl temp_allocator = TempAllocatorImpl( MiB(10) );

	JobSystemThreadPool job_system = JobSystemThreadPool(cMaxPhysicsJobs, cMaxPhysicsBarriers, thread::hardware_concurrency() - 1);

	const uint cMaxBodies = 1024;
	const uint cNumBodyMutexes = 0;
	const uint cMaxBodyPairs = 1024;
	const uint cMaxContactConstraints = 1024;

	BPLayerInterfaceImpl broad_phase_layer_interface;
	ObjectVsBroadPhaseLayerFilterImpl object_vs_broadphase_layer_filter;
	ObjectLayerPairFilterImpl object_vs_object_layer_filter;
	
	PhysicsSystem physics_system;
	MyBodyActivationListener body_activation_listener;
	MyContactListener contact_listener;

	BodyID floor_id = {};
	BodyID sphere_id = {};

	uint step = 0;

};




i32 main(i32 argc, char** argv) {

	// Check if the user entered the project path, and check if the project path is also a valid 'Meka' project.
	ASSERT((argc >= 2), "Expected project path!!!");
	ASSERT((std::filesystem::exists(path(argv[1]) / ".meka")), "Expected the first arguement to be a valid project path. Try ./executable.exe <path to project>");

	mk::AppSpec spec = {};
	spec.Title = "Test";
	spec.Width = 1280;
	spec.Height = 768;
	spec.ProjectPath = path(argv[1]).lexically_normal();

	// Initialize Jolt
	mk::println("Initializing {}JOLT{}\n", LGREEN, RESET);
	RegisterDefaultAllocator();
	Trace = TraceImpl;
	JPH_IF_ENABLE_ASSERTS(AssertFailed = AssertFailedImpl;)
	Factory::sInstance = new Factory();
	RegisterTypes();

	// Init, Run, and Shutdown Application
	mk::Application::Init(spec);
	mk::Application::pushLayer(mk::MakeRef<Test>());
	mk::Application::Run();
	mk::Application::Shutdown();

	// Uninitialize Jolt
	UnregisterTypes();
	delete Factory::sInstance;
	Factory::sInstance = nullptr;
	mk::println("\n{}JOLT{} uninitializing", LRED, RESET);

	return 0;
}