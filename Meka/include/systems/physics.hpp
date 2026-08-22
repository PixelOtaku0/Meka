#pragma once

#include "core.hpp"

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

using namespace JPH;
using namespace JPH::literals;

namespace mk {

    /*
    A wrapper around JOLT's `PhysicsSystem` class
    */
    class PhysicsWorld {
    public:
        PhysicsWorld() = default;

    private:
        PhysicsSystem physicsSystem;
    };

    /*
    A subsystem that manages JOLT's global/static object's lifetime. This subsystem also provides an API for interacting with JOLT 
    */
    class PhysicsManager {
        friend class Application;
    public:
	
    private:
        static void Init();
        static void Shutdown();
    
    private:
        PhysicsManager();
        static PhysicsManager* m_instance;
    };

} // mk