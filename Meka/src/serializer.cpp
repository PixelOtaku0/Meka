#include <systems/assetManager.hpp>
#include <serializer.hpp>
#include <components.hpp>
#include <utils.hpp>
#include <yaml.h>

#include <model.hpp>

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

namespace mk {
    
    void SceneSerializer::serialize(Ref<Scene> scene, path p) {
        YAML::Emitter emitter;

        // The Scene File
        emitter << YAML::BeginMap;

            // Scene data
            emitter << YAML::Key << "Entities";
            emitter << YAML::Value;
                emitter << YAML::BeginSeq;
                    for (auto entity_id: scene->get().view<entt::entity>()) serializeNode(scene, emitter, entity_id);
                emitter << YAML::EndSeq;

        emitter << YAML::EndMap;

        // save to file
        writeF(p, emitter.c_str());
    }
    void SceneSerializer::deserialize(Ref<Scene> scene, path p) {

        if (!std::filesystem::exists(p)) return;

        // Read YAML file
        str file = readF(p);
        YAML::Node node = YAML::Load(file);

        if (!node["Entities"]) return;
        std::vector<Entity> entities;
        entities.resize(node["Entities"].size());

        // Pass 1: Create the entities with the serializedIDs
        if (node["Entities"]) {
            for (i32 i = 0; i < node["Entities"].size(); i++) {
                
                // Get the serializedID
                ASSERT((!!(node["Entities"][i])), "Entity has no id");
                u64 serializedID = node["Entities"][i]["id"].as<u64>();

                // Create new entity
                entities[i] = scene->creatEntity(serializedID);

            }
        }

        // Pass 2: Deserialize each entityNode
        if (node["Entities"]) {
            for (i32 i = 0; i < node["Entities"].size(); i++) {

                println("0");
                
                Entity entity = entities[i];
                auto entityNode = node["Entities"][i];

                // deserialize entity (later, recursively deserialize entities since stuff will be in the form of a tree or scene graph)
                if (!deserializeNode(scene, entityNode, entity)) {
                    println("Failed to load entity");
                    return;
                }
            }
        }
    }

    void SceneSerializer::serializeNode(Ref<Scene> scene, YAML::Emitter& emitter, entt::entity entityId) {

        // Earlt return if the entity ID is null
        if (entityId == entt::null) return;

        // Get the mk::Entity
        Entity e = { entityId, scene.get() };

        // The entity. An entry into the File[Entities] array (tree later)
        emitter << YAML::BeginMap;

            // The entity identifier
            emitter << YAML::Key << "id";
            emitter << YAML::Value << scene->getSerializeID( (u32)entityId );

            // The entity's components
            emitter << YAML::Key << "components";
            emitter << YAML::Value;

                emitter << YAML::BeginMap;

                // Tag Component
                if (e.HasComponent<TagComponent>()) {
                    auto& tagComponent = e.GetComponent<TagComponent>();

                    emitter << YAML::Key << "tag";
                    emitter << YAML::Value << tagComponent.tag;
                }

                // Transform Component
                if (e.HasComponent<TransformComponent>()) {
                    auto& transformComponent = e.GetComponent<TransformComponent>();

                    emitter << YAML::Key << "transform";
                    emitter << YAML::Value;
                        emitter << YAML::BeginMap;
                            emitter << YAML::Key << "position";
                            emitter << YAML::Value << transformComponent.position;
                            emitter << YAML::Key << "orientation";
                            emitter << YAML::Value << transformComponent.orientation;
                            emitter << YAML::Key << "scale";
                            emitter << YAML::Value << transformComponent.scale;
                        emitter << YAML::EndMap;
                }

                // Node Component
                if (e.HasComponent<NodeComponent>()) {
                    auto& nodeComponent = e.GetComponent<NodeComponent>();

                    emitter << YAML::Key << "node";
                    emitter << YAML::Value;
                        emitter << YAML::BeginMap;
                            emitter << YAML::Key << "parent";
                            emitter << YAML::Value << scene->getSerializeID( (u32)nodeComponent.parent );
                            emitter << YAML::Key << "children";
                            emitter << YAML::Flow << YAML::BeginSeq;
                                for (auto& child : nodeComponent.children) emitter << scene->getSerializeID( (u32)child );
                            emitter << YAML::EndSeq;
                        emitter << YAML::EndMap;
                }

                // Camera Component
                if (e.HasComponent<CameraComponent>()) {
                    auto& cameraComponent = e.GetComponent<CameraComponent>();

                    emitter << YAML::Key << "camera";
                    emitter << YAML::Value;
                        emitter << YAML::BeginMap;
                            emitter << YAML::Key << "isPrimary";
                            emitter << YAML::Value << cameraComponent.is_primary;
                            emitter << YAML::Key << "isMovable";
                            emitter << YAML::Value << cameraComponent.is_movable;
                            emitter << YAML::Key << "isRotatable";
                            emitter << YAML::Value << cameraComponent.is_rotatable;
                            emitter << YAML::Key << "aspectRatio";
                            emitter << YAML::Value << cameraComponent.asp;
                            emitter << YAML::Key << "fieldOfView";
                            emitter << YAML::Value << cameraComponent.fov;
                            emitter << YAML::Key << "near";
                            emitter << YAML::Value << cameraComponent.near_clip;
                            emitter << YAML::Key << "far";
                            emitter << YAML::Value << cameraComponent.far_clip;
                        emitter << YAML::EndMap;
                }

                // Light Component
                if (e.HasComponent<LightComponent>()) {
                    auto& lightComponent = e.GetComponent<LightComponent>();

                    emitter << YAML::Key << "light";
                    emitter << YAML::Value;
                        emitter << YAML::BeginMap;
                            emitter << YAML::Key << "type";
                            emitter << YAML::Value << lightComponent.type;
                            emitter << YAML::Key << "enabled";
                            emitter << YAML::Value << lightComponent.enabled;
                            emitter << YAML::Key << "intensity";
                            emitter << YAML::Value << lightComponent.intensity;
                            emitter << YAML::Key << "range";
                            emitter << YAML::Value << lightComponent.range;
                            emitter << YAML::Key << "halfAngle";
                            emitter << YAML::Value << lightComponent.halfAngle;
                            emitter << YAML::Key << "color";
                            emitter << YAML::Value << lightComponent.color;
                        emitter << YAML::EndMap;
                }

                // Model Component
                if (e.HasComponent<ModelComponent>()) {
                    auto& modelComponent = e.GetComponent<ModelComponent>();

                    emitter << YAML::Key << "model";
                    emitter << YAML::Value;
                        emitter << YAML::BeginMap;
                            emitter << YAML::Key << "path";
                            emitter << YAML::Value << AssetManager::getView(modelComponent.handle).metadata.path.string();
                        emitter << YAML::EndMap;
                }

                // The entity's components
                emitter << YAML::EndMap;

        // The entity. An entry into the File[Entities] array (tree later)
        emitter << YAML::EndMap;

    }
    bool SceneSerializer::deserializeNode(Ref<Scene> scene, YAML::Node& node, Entity& entity) {

        // Get the components
        if (!node["components"]) return false;

        println("1");

        // Get Tag Component
        if (node["components"]["tag"]) {
            auto& tagComponent = entity.GetComponent<TagComponent>();

            tagComponent.tag = node["components"]["tag"].as<str>();

            if (tagComponent.tag == "Root") scene->m_root = (entt::entity)entity;
        }
        
        println("2");

        // Get Transform Component
        if (node["components"]["transform"]) {
            auto& transformComponent = entity.GetComponent<TransformComponent>();

            transformComponent.position     = node["components"]["transform"]["position"].as<vec3>();
            transformComponent.orientation  = node["components"]["transform"]["orientation"].as<quat>();
            transformComponent.scale        = node["components"]["transform"]["scale"].as<vec3>();
        }
        
        println("3");
        
        // Get Node Component
        if (node["components"]["node"]) {
            auto& nodeComponent = entity.GetComponent<NodeComponent>();

            // Get the Parent
            u64 parentSerializedID      = node["components"]["node"]["parent"].as<u64>();
            nodeComponent.parent        = { (entt::entity)scene->getRuntimeID( parentSerializedID ), scene.get() };

            // Get the Children
            if (node["components"]["node"]["children"]) {
                nodeComponent.children.resize(node["components"]["node"]["children"].size());

                for (u64 i = 0; i < node["components"]["node"]["children"].size(); i++) {

                    u64 childSerializedID      = node["components"]["node"]["children"][i].as<u64>();
                    nodeComponent.children[i]  = { (entt::entity)scene->getRuntimeID( childSerializedID ), scene.get() };
                }
            }
        }
        
        println("4");

        // Get Camera Component
        if (node["components"]["camera"]) {
            auto& cameraComponent = entity.AddComponent<CameraComponent>();

            cameraComponent.is_primary      = node["components"]["camera"]["IsPrimary"].as<bool>();
            cameraComponent.is_movable      = node["components"]["camera"]["IsMovable"].as<bool>();
            cameraComponent.is_rotatable    = node["components"]["camera"]["IsRotatable"].as<bool>();

            cameraComponent.asp             = node["components"]["camera"]["aspectRatio"].as<f32>();
            cameraComponent.fov             = node["components"]["camera"]["fieldOfView"].as<f32>();
            cameraComponent.near_clip       = node["components"]["camera"]["near"].as<f32>();
            cameraComponent.far_clip        = node["components"]["camera"]["far"].as<f32>();

            cameraComponent.delta           = true;
        }
        
        println("5");

        // Get Light Component
        if (node["components"]["light"]) {
            auto& lightComponent = entity.AddComponent<LightComponent>();

            lightComponent.type             = node["components"]["light"]["type"].as<u32>();
            lightComponent.enabled          = node["components"]["light"]["enabled"].as<bool>();

            lightComponent.intensity        = node["components"]["light"]["intensity"].as<f32>();
            lightComponent.range            = node["components"]["light"]["range"].as<f32>();
            lightComponent.halfAngle        = node["components"]["light"]["halfAngle"].as<f32>();

            lightComponent.color            = node["components"]["light"]["color"].as<vec3>();
        }
        
        println("6");

        // Get Model Component
        if (node["components"]["model"]) {
            auto& modelComponent = entity.AddComponent<ModelComponent>();

            path modelPath = node["components"]["model"]["path"].as<str>();
            modelComponent.handle             = AssetManager::loadModel(modelPath, {});
        }
        
        println("7");

        return true;
    }

} // mk