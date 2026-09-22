void DrawRigidBodyComponentUI(Entity entity, RigidBodyComponent& rb, PhysicsManager& physics)
{
    if (ImGui::CollapsingHeader("Rigid Body"))
    {
        auto* bodyInterface = physics.GetBodyInterface();

        // Motion Type
        const char* motionTypes[] = { "Static", "Kinematic", "Dynamic" };
        int currentType = static_cast<int>(rb.MotionType);
        if (ImGui::Combo("Motion Type", &currentType, motionTypes, 3))
        {
            rb.MotionType = static_cast<MotionType>(currentType);
            if (rb.BodyID.IsInvalid() == false)
            {
                JPH::EMotionType joltType = JPH::EMotionType::Static;
                if (rb.MotionType == MotionType::Kinematic) joltType = JPH::EMotionType::Kinematic;
                if (rb.MotionType == MotionType::Dynamic)   joltType = JPH::EMotionType::Dynamic;

                bodyInterface->SetMotionType(rb.BodyID, joltType, JPH::EActivation::Activate);
            }
        }

        // Friction
        if (ImGui::SliderFloat("Friction", &rb.Friction, 0.0f, 1.0f))
        {
            if (!rb.BodyID.IsInvalid())
                bodyInterface->SetFriction(rb.BodyID, rb.Friction);
        }

        // Restitution
        if (ImGui::SliderFloat("Restitution", &rb.Restitution, 0.0f, 1.0f))
        {
            if (!rb.BodyID.IsInvalid())
                bodyInterface->SetRestitution(rb.BodyID, rb.Restitution);
        }
    }
}

void DrawColliderComponentUI(Entity entity, ColliderComponent& collider, RigidBodyComponent* rb, PhysicsManager& physics)
{
    if (ImGui::CollapsingHeader("Collider"))
    {
        bool shapeChanged = false;

        // Shape Selection (Must-haves: Box, Sphere, Capsule)
        const char* shapeTypes[] = { "Box", "Sphere", "Capsule" };
        int currentShape = static_cast<int>(collider.Type);
        if (ImGui::Combo("Shape Type", &currentShape, shapeTypes, 3))
        {
            collider.Type = static_cast<ColliderType>(currentShape);
            shapeChanged = true;
        }

        // Shape Parameters
        if (collider.Type == ColliderType::Box)
        {
            if (ImGui::DragFloat3("Half Extents", &collider.BoxHalfExtents.x, 0.05f, 0.01f, 100.0f))
                shapeChanged = true;
        }
        else if (collider.Type == ColliderType::Sphere)
        {
            if (ImGui::DragFloat("Radius", &collider.SphereRadius, 0.05f, 0.01f, 100.0f))
                shapeChanged = true;
        }
        else if (collider.Type == ColliderType::Capsule)
        {
            if (ImGui::DragFloat("Half Height", &collider.CapsuleHalfHeight, 0.05f, 0.01f, 100.0f) ||
                ImGui::DragFloat("Radius", &collider.CapsuleRadius, 0.05f, 0.01f, 100.0f))
            {
                shapeChanged = true;
            }
        }

        // Rebuild and assign shape if modified
        if (shapeChanged)
        {
            collider.Shape = physics.CreateShape(collider); // Rebuilds JPH::ShapeRefC

            if (rb && !rb->BodyID.IsInvalid())
            {
                physics.GetBodyInterface()->SetShape(
                    rb->BodyID, 
                    collider.Shape, 
                    true, // Recompute mass properties automatically
                    JPH::EActivation::Activate
                );
            }
        }
    }
}