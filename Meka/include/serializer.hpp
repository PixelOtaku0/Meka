#pragma once

#include <core.hpp>
#include <scene.hpp>

namespace YAML {
    class Emitter;
    class Node;
} // YAML

namespace mk {

    class SceneSerializer {
    public:
        SceneSerializer() = delete;
        static void serialize(Ref<class Scene> scene, path p);
        static void deserialize(Ref<class Scene> scene, path p);

    private:
        static void serializeNode(Ref<Scene> scene, class YAML::Emitter& emitter, entt::entity entityId);
        static bool deserializeNode(Ref<Scene> scene, class YAML::Node& node, Entity& entity);
    };

} // mk