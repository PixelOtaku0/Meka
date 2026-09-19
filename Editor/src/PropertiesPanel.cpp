#include <Editor.hpp>
#include <Widgets.hpp>
#include <PropertiesPanel.hpp>
#include <ContentBrowserPanel.hpp>

namespace mk {
	
	template<typename T>
	void drawComponent(const char* name, Entity& e, std::function<void(Entity&, T&)> func = nullptr) {

		ImGuiTreeNodeFlags treeNodeFlags = 0;
		treeNodeFlags |= ImGuiTreeNodeFlags_DefaultOpen;
		treeNodeFlags |= ImGuiTreeNodeFlags_SpanAvailWidth;
		treeNodeFlags |= ImGuiTreeNodeFlags_FramePadding;

		T* ptrComponent = e.TryGetComponent<T>();
		if (ptrComponent) {

			// ID unique to this component specific type
			u64 __id = typeid(T).hash_code();

			// draw the tree node
			T& component = *ptrComponent;
			if (ImGui::TreeNodeEx((void*)__id, treeNodeFlags, name)) {

				bool componentRemoved = false;
					
				// open popup on right click.
				const char* popupID = "ComponentRemovePopup";
				if (ImGui::IsItemClicked(ImGuiMouseButton_Right)) ImGui::OpenPopup(popupID);
				if (ImGui::BeginPopup(popupID)) {
						
					ImGui::Text("Remove Component???");
					ImGui::Spacing();

						if (ImGui::Button("Y")) {
						e.RemoveComponent<T>();
						componentRemoved = true;
						ImGui::CloseCurrentPopup();
					}
					ImGui::SameLine();
					if (ImGui::Button("N")) {
						ImGui::CloseCurrentPopup();
					}

					ImGui::EndPopup();
				}

				if (func && !componentRemoved) func(e, component);
				// println("calling TreePop in {} at {}", __FILE__, __LINE__);
				ImGui::TreePop();
			}
		}

		ImGui::Spacing();
	}

	void PropertiesPanelDraw(struct EditorContext* context) {
		if (ImGui::IsWindowHovered()) context->focused = Panel::Properties;

		if (context->selectedEntity) {

			// Tag Component
			TagComponent& tagComponent = context->selectedEntity.GetComponent<TagComponent>();
			drawTextEdit("Tag", tagComponent.tag);
			ImGui::Spacing();

			// Transform Component
			TransformComponent& transformComponent = context->selectedEntity.GetComponent<TransformComponent>();
			drawDragFloat3("Position", transformComponent.position);
			if (drawDragFloat3("Rotation", transformComponent.eulerCache)) transformComponent.orientation = glm::normalize(quat(glm::radians(transformComponent.eulerCache)));
			drawDragFloat3("Scale", transformComponent.scale, vec3(1.0f));
			ImGui::Spacing();

			// Camera Component
			drawComponent<CameraComponent>("Camera", context->selectedEntity, [&](Entity &e, CameraComponent &c) -> void {

				// Toggle basic settings
				drawCheckBox("IsMovable", c.is_movable);
				drawCheckBox("IsRotatable", c.is_rotatable);
				drawCheckBox("Primary", c.is_primary);

				// Camera settings
				drawDragFloat("Aspect", c.asp, 1.0f);
				drawDragFloat("FOV", c.fov, 60.0f);
				drawDragFloat("Near", c.near_clip, 0.001f);
				drawDragFloat("Far", c.far_clip, 1000.0f);

			});
			
			// Light Component
			drawComponent<LightComponent>("Light", context->selectedEntity, [&](Entity &e, LightComponent &c) -> void {

				// Type DropDown
				u64 selection = c.type;
				std::array<str, 3> lightTypes = { "DIRECTIONAL", "POINT", "SPOT" };
				if (drawDropDown("Type", lightTypes, selection)) c.type = static_cast<u8>(selection);
				
				drawCheckBox("Enabled", c.enabled);
				drawDragFloat("Intensity", c.intensity);
				if (c.type != 0) drawDragFloat("Range", c.range);
				if (c.type == 2) drawDragFloat("Angle", c.halfAngle);
				drawColorPicker3("Color", c.color);
				
			});

			// Model Component
			drawComponent<ModelComponent>("Model", context->selectedEntity, [&](Entity &e, ModelComponent &c) -> void {

				// get the model metadata and data.
				AssetView view = {};
				Ref<Model> model = nullptr;
				if (c.handle) {
					view = AssetManager::getView(c.handle);
					model = std::dynamic_pointer_cast<Model>(view.asset);
				}

				// display the name of the model if it has been set, otherwise display empty
				str modelName = (c.handle) ? view.metadata.path.filename().string() : "Empty";
				ImGui::Text(modelName.c_str());

				// do some stuff if the user drags a model over the label.
				if (ImGui::BeginDragDropTarget()) {
					if (const ImGuiPayload *payload = ImGui::AcceptDragDropPayload(ContentBrowserItemModel)) {
						const char *path = (const char *)payload->Data;
						// get the model handle
						c.handle = AssetManager::getHandle(path);
						AssetView view = AssetManager::getView(c.handle);
						// if the model is not loaded, load it.
						if (!view.asset) AssetManager::loadModel(path, {});
					}
					ImGui::EndDragDropTarget();
				}
				
				// draw tooltip.
				if (c.handle) {
					if (ImGui::BeginItemTooltip()) {
						ImGui::Text("fullpath: %s\nhandle: %d", view.metadata.path.string().c_str(), c.handle);
						ImGui::EndTooltip();
					}
				}

				// draw the meshes and stuff
				if (model) {
					ImVec2 contentRegion = ImGui::GetContentRegionAvail();
					
					if (ImGui::BeginChild("Meshes")) {
						for (auto& [name, mesh] : model->getMeshes()) {
							if (ImGui::Selectable(name.c_str())) {
								context->selectedMaterial = mesh.material;
							}
						}
						ImGui::EndChild();
					}
				}
			});
			
			// RigidBody Component
			drawComponent<BodyComponent>("RigidBody", context->selectedEntity, [&](Entity &e, BodyComponent &c) -> void {
				if (!e.HasComponent<ColliderComponent>()) {
					ImGui::TextColored(ImVec4(0.9f, 0.9f, 0.3f, 1.0f), "Add a Collider");
					return;
				}
			});
			
			// Collider Component
			drawComponent<ColliderComponent>("Collider", context->selectedEntity, [&](Entity &e, ColliderComponent &c) -> void {

				// CollisionShape DropDown
				u64 selection = c.shape;
				std::array<str, 7> collisionShapeTypes = { 
					"NONE",
					"SPHERE",
					"BOX",
					"CAPSULE",
					"CYLINDER",
					"HEIGHTMAP",
					"PLANE",
				};

				if (drawDropDown("Type", collisionShapeTypes, selection)) {

					// update the shape thingy
					c.shape = (ColliderComponent::CollisionShape)selection;
				}

			});



			// Add Component
			ImGui::Spacing();
			ImGui::Separator();

			const char* label = "Add Component";
			const char* popupId = "AddComponentPopup";

			ImVec2 labelSize = ImGui::CalcTextSize(label);
			ImVec2 contentRegion = ImGui::GetContentRegionAvail();
			ImVec2 buttonSize = { contentRegion.x * 0.80f, labelSize.y * 1.60f };

        	f32 buttonWidth = (buttonSize.x != 0.0f) ? buttonSize.x : ImGui::CalcTextSize(label).x;
        	f32 buttonX = (contentRegion.x - buttonWidth) / 2.0f;

        	ImGui::SetCursorPosX(buttonX);

			if (ImGui::Button(label, buttonSize)) ImGui::OpenPopup(popupId);
			if (ImGui::BeginPopup(popupId)) {

				// titlebar.
				ImGui::Text("Select a component");

				// list of components.
				const char *components[] = { "Camera", "Light", "Model", "RigidBody", "Collider" }; // TODO: find a more centralized place for this.
				bool selected = false;

				// component list window.
				if (ImGui::BeginChild("ComponentList", ImVec2(320, 240))) {
					
					// iterate over all the presets and pick something
					for (i32 i = 0; i < 5; i++) {
						if (ImGui::Selectable(components[i], selected)) {
							switch (i) {
								case 0: if (!context->selectedEntity.HasComponent<CameraComponent>())		context->selectedEntity.AddComponent<CameraComponent>();	break;
								case 1: if (!context->selectedEntity.HasComponent<LightComponent>())		context->selectedEntity.AddComponent<LightComponent>();		break;
								case 2: if (!context->selectedEntity.HasComponent<ModelComponent>())		context->selectedEntity.AddComponent<ModelComponent>();		break;
								case 3: if (!context->selectedEntity.HasComponent<BodyComponent>())			context->selectedEntity.AddComponent<BodyComponent>();		break;
								case 4: if (!context->selectedEntity.HasComponent<ColliderComponent>())		context->selectedEntity.AddComponent<ColliderComponent>();	break;
								default: break;
							}

						ImGui::CloseCurrentPopup();
						}
					}

				ImGui::EndChild();
				}

			ImGui::EndPopup();
			}
		}
	}

} // mk