#include <serializer.hpp>
#include <yaml.h>

// operator overloads
YAML::Emitter& operator<<(YAML::Emitter& e, const vec2& v) {
    e << YAML::Flow;
    e << YAML::BeginSeq << v.x << v.y << YAML::EndSeq;
    return e;
}
YAML::Emitter& operator<<(YAML::Emitter& e, const vec3& v) {
    e << YAML::Flow;
    e << YAML::BeginSeq << v.x << v.y << v.z << YAML::EndSeq;
    return e;
}
YAML::Emitter& operator<<(YAML::Emitter& e, const vec4& v) {
    e << YAML::Flow;
    e << YAML::BeginSeq << v.x << v.y << v.z << v.w << YAML::EndSeq;
    return e;
}
YAML::Emitter& operator<<(YAML::Emitter& e, const quat& v) {
    e << YAML::Flow;
    e << YAML::BeginSeq << v.w << v.x << v.y << v.z << YAML::EndSeq;
    return e;
}

// template specialization
namespace YAML {
    template<>
    struct convert<vec2> {
        static Node encode(const vec2& rhs) {
            Node node;
            node.push_back(rhs.x);
            node.push_back(rhs.y);
            return node;
        }

        static bool decode(const Node& node, vec2& rhs) {
            if (!node.IsSequence() || node.size() != 2) return false;

            rhs.x = node[0].as<f64>();
            rhs.y = node[1].as<f64>();
            return true;
        }
    };

    template<>
    struct convert<vec3> {
        static Node encode(const vec3& rhs) {
            Node node;
            node.push_back(rhs.x);
            node.push_back(rhs.y);
            node.push_back(rhs.z);
            return node;
        }

        static bool decode(const Node& node, vec3& rhs) {
            if (!node.IsSequence() || node.size() != 3) return false;

            rhs.x = node[0].as<f64>();
            rhs.y = node[1].as<f64>();
            rhs.z = node[2].as<f64>();
            return true;
        }
    };

    template<>
    struct convert<vec4> {
        static Node encode(const vec4& rhs) {
            Node node;
            node.push_back(rhs.x);
            node.push_back(rhs.y);
            node.push_back(rhs.z);
            node.push_back(rhs.w);
            return node;
        }

        static bool decode(const Node& node, vec4& rhs) {
            if (!node.IsSequence() || node.size() != 4) return false;

            rhs.x = node[0].as<f64>();
            rhs.y = node[1].as<f64>();
            rhs.z = node[2].as<f64>();
            rhs.w = node[3].as<f64>();
            return true;
        }
    };

    template<>
    struct convert<quat> {
        static Node encode(const quat& rhs) {
            Node node;
            node.push_back(rhs.w);
            node.push_back(rhs.x);
            node.push_back(rhs.y);
            node.push_back(rhs.z);
            return node;
        }

        static bool decode(const Node& node, quat& rhs) {
            if (!node.IsSequence() || node.size() != 4) return false;

            rhs.w = node[0].as<f64>();
            rhs.x = node[1].as<f64>();
            rhs.y = node[2].as<f64>();
            rhs.z = node[3].as<f64>();
            return true;
        }
    };
}

namespace MK {
    
    void SceneSerializer::serialize(Ref<Scene> scene, path p) {
        
    }
    void SceneSerializer::deserialize(Ref<Scene> scene, path p) {
        
    }

    void SceneSerializer::serializeNode(Ref<Scene> scene, YAML::Emitter& emitter, u32 entityId) {

    }
    bool SceneSerializer::deserializeNode(Ref<Scene> scene, YAML::Node& node, Entity& entity) {
        return false;
    }

} // MK