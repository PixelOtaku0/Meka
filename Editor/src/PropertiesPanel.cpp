#include <Editor.hpp>
#include <Widgets.hpp>
#include <PropertiesPanel.hpp>
#include <ContentBrowserPanel.hpp>

namespace mk {

	PropertiesPanel::PropertiesPanel(EditorContext *context) : EditorPanel(context) {}

	void PropertiesPanel::draw() {
		if (ImGui::Begin("Properties")) {

			if (ImGui::IsWindowHovered())
				m_context->focused = Panel::Properties;

			if (m_context->selectedEntity) {

				// Tag Component
				TagComponent& tagComponent = m_context->selectedEntity.GetComponent<TagComponent>();
				drawTextEdit("Tag", tagComponent.tag);
				ImGui::Spacing();

				// Transform Component
				TransformComponent& transformComponent = m_context->selectedEntity.GetComponent<TransformComponent>();
				drawDragFloat3("Position", transformComponent.position);
				if (drawDragFloat3("Rotation", transformComponent.eulerCache)) transformComponent.orientation = glm::normalize(quat(glm::radians(transformComponent.eulerCache)));
				drawDragFloat3("Scale", transformComponent.scale, vec3(1.0f));
				ImGui::Spacing();


				// Camera Component
				drawComponent<CameraComponent>("Camera", m_context->selectedEntity, [&](Entity &e, CameraComponent &c) -> void {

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
				drawComponent<LightComponent>("Light", m_context->selectedEntity, [&](Entity &e, LightComponent &c) -> void {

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

				drawComponent<ModelComponent>("Model", m_context->selectedEntity, [&](Entity &e, ModelComponent &c) -> void {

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

						ImGui::Text("Meshes:");
						for (auto& [k, v] : model->getMeshes()) {
							ImGui::Text("%s", k.c_str());
							ImGui::SameLine();

							// Select the material
							str btnLabel = std::format(" ###{}", k);
							if (ImGui::Button(btnLabel.c_str())) m_context->selectedMaterial = v.material;
						}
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
					const char *components[] = { "Camera", "Light", "Model", "RigidBody", "Collider", "Script" }; // TODO: find a more centralized place for this.
					bool selected = false;

					// component list window.
					if (ImGui::BeginChild("ComponentList", ImVec2(320, 240))) {

							// iterate over all the presets and pick something
						for (i32 i = 0; i < 6; i++) {
							if (ImGui::Selectable(components[i], selected)) {

								switch (i) {
								case 0: if (!m_context->selectedEntity.HasComponent<CameraComponent>())		m_context->selectedEntity.AddComponent<CameraComponent>();	break;
								case 1: if (!m_context->selectedEntity.HasComponent<LightComponent>())		m_context->selectedEntity.AddComponent<LightComponent>();	break;
								case 2: if (!m_context->selectedEntity.HasComponent<ModelComponent>())		m_context->selectedEntity.AddComponent<ModelComponent>();	break;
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

		// End the `Properties` panel window
		ImGui::End();	
	}

} // mk