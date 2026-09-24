#pragma once

#include <core.hpp>
#include <scene.hpp>

// Include boilerplate Jolt stuff
#include <Jolt/Jolt.h>
#include <Jolt/RegisterTypes.h>
#include <Jolt/Core/Factory.h>
#include <Jolt/Core/TempAllocator.h>
#include <Jolt/Core/JobSystemThreadPool.h>
#include <Jolt/Physics/PhysicsSettings.h>
#include <Jolt/Physics/PhysicsSystem.h>

// Include Shape types
#include <Jolt/Physics/Collision/Shape/EmptyShape.h>
#include <Jolt/Physics/Collision/Shape/SphereShape.h>
#include <Jolt/Physics/Collision/Shape/BoxShape.h>
#include <Jolt/Physics/Collision/Shape/CapsuleShape.h>
#include <Jolt/Physics/Collision/Shape/CylinderShape.h>
#include <Jolt/Physics/Collision/Shape/HeightFieldShape.h>
#include <Jolt/Physics/Collision/Shape/PlaneShape.h>

// Include Body and Activation Listeners
#include <Jolt/Physics/Body/BodyCreationSettings.h>
#include <Jolt/Physics/Body/BodyActivationListener.h>

// Include simple DebugRenderer base. TODO: Implement a fully custom debug renderer
#include <Jolt/Renderer/DebugRendererSimple.h>

using namespace JPH;
using namespace JPH::literals;

namespace mk {

    class PhysicsManager;

    // Layer that objects can be in, determines which other objects it can collide with
    // Typically you at least want to have 1 layer for moving bodies and 1 layer for static bodies, but you can have more
    // layers if you want. E.g. you could have a layer for high detail collision (which is not used by the physics simulation
    // but only if you do collision testing).
    namespace Layers {
        static constexpr ObjectLayer NON_MOVING = 0;
        static constexpr ObjectLayer MOVING = 1;
        static constexpr ObjectLayer NUM_LAYERS = 2;
    };

    // Each broadphase layer results in a separate bounding volume tree in the broad phase. You at least want to have
    // a layer for non-moving and moving objects to avoid having to update a tree full of static objects every frame.
    // You can have a 1-on-1 mapping between object layers and broadphase layers (like in this case) but if you have
    // many object layers you'll be creating many broad phase trees, which is not efficient. If you want to fine tune
    // your broadphase layers define JPH_TRACK_BROADPHASE_STATS and look at the stats reported on the TTY.
    namespace BroadPhaseLayers {
        static constexpr BroadPhaseLayer    NON_MOVING(0);
        static constexpr BroadPhaseLayer    MOVING(1);
        static constexpr uint               NUM_LAYERS(2);
    };


    /// Class that determines if two object layers can collide
    class ObjectLayerPairFilterImpl : public ObjectLayerPairFilter {
    public:
        virtual bool ShouldCollide(ObjectLayer inObject1, ObjectLayer inObject2) const override;
    };


    // BroadPhaseLayerInterface implementation
    // This defines a mapping between object and broadphase layers.
    class BPLayerInterfaceImpl final : public BroadPhaseLayerInterface {
    public:
		BPLayerInterfaceImpl();

        virtual uint GetNumBroadPhaseLayers() const override;
        virtual BroadPhaseLayer	GetBroadPhaseLayer(ObjectLayer inLayer) const override;

#if defined(JPH_EXTERNAL_PROFILE) || defined(JPH_PROFILE_ENABLED)
        virtual const char* GetBroadPhaseLayerName(BroadPhaseLayer inLayer) const override;
#endif // JPH_EXTERNAL_PROFILE || JPH_PROFILE_ENABLED

    private:
        BroadPhaseLayer	mObjectToBroadPhase[Layers::NUM_LAYERS];
    };


    /// Class that determines if an object layer can collide with a broadphase layer
    class ObjectVsBroadPhaseLayerFilterImpl : public ObjectVsBroadPhaseLayerFilter {
    public:
        virtual bool ShouldCollide(ObjectLayer inLayer1, BroadPhaseLayer inLayer2) const override;
    };


    // Contact listener
    class ContactListenerImpl : public ContactListener {
    public:
        virtual ValidateResult OnContactValidate(const Body &inBody1, const Body &inBody2, RVec3Arg inBaseOffset, const CollideShapeResult &inCollisionResult) override;
        virtual void OnContactAdded(const Body &inBody1, const Body &inBody2, const ContactManifold &inManifold, ContactSettings &ioSettings) override;
        virtual void OnContactPersisted(const Body &inBody1, const Body &inBody2, const ContactManifold &inManifold, ContactSettings &ioSettings) override;
        virtual void OnContactRemoved(const SubShapeIDPair &inSubShapePair) override;
    };


    // Body activation listener
    class BodyActivationListenerImpl : public BodyActivationListener {
    public:
        virtual void OnBodyActivated(const BodyID &inBodyID, uint64 inBodyUserData) override;
        virtual void OnBodyDeactivated(const BodyID &inBodyID, uint64 inBodyUserData) override;
    };
    
    // Debug renderer
    class DebugRendererImpl : public JPH::DebugRendererSimple {
    public:
        DebugRendererImpl();
        virtual ~DebugRendererImpl() override = default;

        virtual void DrawLine(JPH::RVec3Arg inFrom, JPH::RVec3Arg inTo, JPH::ColorArg inColor) override;
        virtual void DrawTriangle(JPH::RVec3Arg inV1, JPH::RVec3Arg inV2, JPH::RVec3Arg inV3, JPH::ColorArg inColor, ECastShadow inCastShadow) override;
        virtual void DrawText3D(JPH::RVec3Arg inPosition, const string_view &inString, JPH::ColorArg inColor, float inHeight) override;
    };
    

    /*
    A wrapper around JOLT's `PhysicsSystem` class
    */
    class PhysicsWorld {
        friend class PhysicsManager;
    public:
        PhysicsWorld();
        ~PhysicsWorld();

    private:
        // TODO: Find less abitrary values to use when initializing the physics world

        TempAllocatorImpl temp_allocator = TempAllocatorImpl( MiB(4) );

        JobSystemThreadPool job_system = JobSystemThreadPool(cMaxPhysicsJobs, cMaxPhysicsBarriers, std::max(thread::hardware_concurrency() - 1, 1U));

        const uint cMaxBodies = 1024;
        const uint cNumBodyMutexes = 0;
        const uint cMaxBodyPairs = 1024;
        const uint cMaxContactConstraints = 1024;

        BPLayerInterfaceImpl broad_phase_layer_interface;
        ObjectVsBroadPhaseLayerFilterImpl object_vs_broadphase_layer_filter;
        ObjectLayerPairFilterImpl object_vs_object_layer_filter;

        PhysicsSystem physics_system;

        BodyActivationListenerImpl body_activation_listener;
        ContactListenerImpl contact_listener;

        // BodyID floor_id = {};
        // BodyID sphere_id = {};
    };

    /*
    A subsystem that manages JOLT's global/static object's lifetime. This subsystem also provides an API for interacting with JOLT 
    */
    class PhysicsManager {
        friend class Application;
    public:

        static BodyInterface& getBodyInterface();
        static void createCollider(Entity e);
        static void createBody(Entity e);
        static void destroyBody(BodyID id);
    
        static void update(Ref<Scene> scene, f32 dt);
        static void drawBodies();
	
    private:
        static void Init();
        static void Shutdown();
        
    
    private:
        PhysicsManager();
        static PhysicsManager* m_instance;

        u32 m_bodyDeltaCount = 0u;
        f32 m_accumulator = 0.0f;

        Scoped<PhysicsWorld> m_physicsWorld = nullptr;
        Scoped<DebugRendererImpl> m_debugRenderer = nullptr;
    };

} // mk