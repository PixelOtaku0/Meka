#pragma once

#include "config.hpp"
#include "scene.hpp"

namespace YAML {
    class Emitter;
    class Node;
} // YAML

namespace MK {

    class SceneSerializer {
    public:
        SceneSerializer() = delete;
        static void serialize(Ref<Scene> scene, path p);
        static void deserialize(Ref<Scene> scene, path p);

    private:
        static void serializeNode(Ref<Scene> scene, class YAML::Emitter& emitter, u32 entityId);
        static bool deserializeNode(Ref<Scene> scene, class YAML::Node& node, Entity& entity);
    };

} // MK