#include <Editor.hpp>
#include <PropertiesPanel.hpp>
#include <ContentBrowserPanel.hpp>

namespace MK {

	PropertiesPanel::PropertiesPanel(EditorContext* context) : EditorPanel(context) {}

	void PropertiesPanel::draw() {
		if (ImGui::Begin("Properties")) {

			if (ImGui::IsWindowHovered()) m_context->focused = Panel::Properties;

			if (m_context->selectedEntity) {

				// Tag Component
				auto* tagComponent = m_context->selectedEntity.TryGetComponent<TagComponent>();
				if (tagComponent) {

					char buf[256];
					memset(buf, 0, sizeof(buf));
					strcpy_s(buf, sizeof(buf), tagComponent->tag.c_str());

					if (ImGui::InputText("Tag", buf, sizeof(buf))) {
						tagComponent->tag = str(buf);
					}
				}

				// Transform Component
				drawComponent<TransformComponent>("Transform", m_context->selectedEntity, [&](Entity& e, TransformComponent& c) -> void {

					drawDragFloat3("Position", c.position);
					if (drawDragFloat3("Rotation", c.eulerCache)) c.orientation = glm::normalize(quat(glm::radians(c.eulerCache)));
					drawDragFloat3("Scale", c.scale, vec3(1.0f));
				});


				// Camera Component
				drawComponent<CameraComponent>("Camera", m_context->selectedEntity, [&](Entity& e, CameraComponent& c) -> void {

					// Toggle basic settings
					drawCheckBox("IsMovable", c.is_movable);
					drawCheckBox("IsRotatable", c.is_rotatable);
					drawCheckBox("Primary", c.is_primary);

					// Camera settings
					drawDragFloat("Aspect", c.cam.asp, 1.0f);               // TODO: Add a toggle for the aspect ratio changing thingy.
					drawDragFloat("FOV", c.cam.fov, 60.0f);
					drawDragFloat("Near", c.cam.near_clip, 0.001f);
					drawDragFloat("Far", c.cam.far_clip, 1000.0f);
					});


				// Light Component
				drawComponent<LightComponent>("Light", m_context->selectedEntity, [&](Entity& e, LightComponent& c) -> void {

					const char* lightTypes[] = { "DIRECTIONAL", "POINT" };
					u64 selectedLightType = (c.lightVector.w == 0.0f) ? 0 : 1;

					// Light type combo box.
					if (ImGui::BeginCombo("Type", lightTypes[selectedLightType])) {
						for (u64 i = 0; i < 2; i++) {
							const bool isSelected = (i == selectedLightType);
							if (ImGui::Selectable(lightTypes[i], isSelected)) c.lightVector.w = static_cast<f64>(i);	// modify the light vector if a selectable is selected.
							if (isSelected) ImGui::SetItemDefaultFocus();												// emphasize the selected item
						}
						ImGui::EndCombo();
					}

					// Color pickers
					ImGui::ColorEdit3("Ambient", glm::value_ptr(c.ambient));
					ImGui::ColorEdit3("Diffuse", glm::value_ptr(c.diffuse));
					ImGui::ColorEdit3("Specular", glm::value_ptr(c.specular));

					// Point light settings
					if (selectedLightType == 1) {
						drawDragFloat("Quadratic", c.quadratic, 0.0f);
						drawDragFloat("Linear", c.linear, 0.0f);
						drawDragFloat("Constant", c.constant, 1.0f);
					}
				});

				drawComponent<ModelComponent>("Mesh", m_context->selectedEntity, [&](Entity& e, ModelComponent& c) -> void {
					if (c.handle) {

						// get the model metadata and data.
						AssetView view = AssetManager::getView(c.handle);
						Ref<Model> model = std::dynamic_pointer_cast<Model>(view.asset);

						ImGui::Text("Model");
						ImGui::Text("%s", view.metadata.path.c_str());		// TODO: rewrite this such that I can still drag a different model into the thingy


						// if the model is loaded.
						if (model) {
							ImGui::Text("Meshes");

							i32 i = 0;
							for (auto& [name, mesh] : model->getMeshes()) {

								Ref<Material> material = AssetManager::getMaterial(mesh.material);

								ImGuiTreeNodeFlags treeNodeFlags = 0;
								treeNodeFlags |= ImGuiTreeNodeFlags_SpanAvailWidth;
								treeNodeFlags |= ImGuiTreeNodeFlags_FramePadding;
						
								if (ImGui::TreeNodeEx((void*)(intptr_t)i++, treeNodeFlags, "%s", name.c_str())) {

									// TODO: add more material stuff here.

									f32& shininess = material->getShininess();
									drawDragFloat("Shininess", shininess, 1.0f);

									ImGui::TreePop();
								}
							}
						}
					}
					else {
						ImGui::Text("Empty");

						if (ImGui::BeginDragDropTarget()) {
							if (const ImGuiPayload* payload = ImGui::AcceptDragDropPayload(ContentBrowserItemModel)) {
								const char* path = (const char*)payload->Data;

								// get the model handle
								c.handle = AssetManager::getHandle(path);
								AssetView view = AssetManager::getView(c.handle);

								// if the model is not loaded, load it.
								if (!view.asset) AssetManager::loadModel(path, {});
							}
							ImGui::EndDragDropTarget();
						}
					}
				});

				// Add Component
				if (m_context->focused == Panel::Properties && Input::IsKeyPressed(KEY_LEFT_CTRL) && Input::IsKeyJustPressed(KEY_A))
					ImGui::OpenPopup("AddComponentMenu");

				if (ImGui::BeginPopup("AddComponentMenu")) {
					drawAddComponentPopup();
					ImGui::EndPopup();
				}
			}
		}
		ImGui::End();
	}


	void PropertiesPanel::drawAddComponentPopup() {

		// titlebar.
		ImGui::Text("Pick a compoenent");
		ImGui::Separator();

		// list of components.
		const char* components[] = { "Camera", "Light", "Model", "RigidBody", "Collider", "Script" };	// TODO: find a more centralized place for this.
		bool selected = false;

		// component list window.
		if (ImGui::BeginChild("ComponentList", ImVec2(320, 240))) {

			// iterate over all the presets and pick something
			for (i32 i = 0; i < 6; i++) {
				if (ImGui::Selectable(components[i], selected)) {

					std::cout << "selected the : '" << components[i] << "'\n";
					switch (i) {
					case 0: if (!m_context->selectedEntity.HasComponent<CameraComponent>()) m_context->selectedEntity.AddComponent<CameraComponent>(); break;
					case 1: if (!m_context->selectedEntity.HasComponent<LightComponent>()) m_context->selectedEntity.AddComponent<LightComponent>(); break;
					case 2: if (!m_context->selectedEntity.HasComponent<ModelComponent>()) m_context->selectedEntity.AddComponent<ModelComponent>(); break;

						// case 3: if (!m_context->selectedEntity.HasComponent<CameraComponent>()) m_context->selectedEntity.AddComponent<CameraComponent>(); break;
						// case 4: if (!m_context->selectedEntity.HasComponent<CameraComponent>()) m_context->selectedEntity.AddComponent<CameraComponent>(); break;
						// case 5: if (!m_context->selectedEntity.HasComponent<CameraComponent>()) m_context->selectedEntity.AddComponent<CameraComponent>(); break;
					}

					ImGui::CloseCurrentPopup();
				}
			}

			ImGui::EndChild();
		}
	}


	bool PropertiesPanel::drawCheckBox(str label, bool& value) {
		bool result = false;

		ImGuiIO& io = ImGui::GetIO();
		ImGuiStyle& style = ImGui::GetStyle();

		f32 lineHeight = io.Fonts->Fonts[0]->FontSize + style.FramePadding.y * 2.0f;
		ImVec2 buttonSize = { lineHeight, lineHeight };

		ImGui::PushID(label.c_str());

		if (ImGui::BeginTable("CheckBoxTable", 2)) {

			// Column 0: The Label
			ImGui::TableNextColumn();
			ImGui::AlignTextToFramePadding();
			ImGui::TextUnformatted(label.c_str());

			// Column 1: The XYZ controllers
			ImGui::TableNextColumn();
			if (ImGui::Checkbox("##CheckBox", &value)) result = true;

			// End Table
			ImGui::EndTable();
		}

		ImGui::PopID();

		return result;
	}

	bool PropertiesPanel::drawDragFloat(str label, f32& value, f32 resetValue) {
		bool result = false;

		ImGuiIO& io = ImGui::GetIO();
		ImGuiStyle& style = ImGui::GetStyle();

		f32 lineHeight = io.Fonts->Fonts[0]->FontSize + style.FramePadding.y * 2.0f;
		ImVec2 buttonSize = { lineHeight, lineHeight };

		ImGui::PushID(label.c_str());

		if (ImGui::BeginTable("FloatTable", 2)) {

			// Column 0: The Label
			ImGui::TableNextColumn();
			ImGui::AlignTextToFramePadding();
			ImGui::TextUnformatted(label.c_str());

			// Column 1: The XYZ controllers
			ImGui::TableNextColumn();

			if (ImGui::Button("##Reset", buttonSize)) {
				value = resetValue;
			}
			ImGui::SameLine(0.0f, 2.0f);
			result = result |= ImGui::DragFloat("##X", &value, 0.1f, 0.0f, 0.0f, "%.3f");

			// End Table
			ImGui::EndTable();
		}

		ImGui::PopID();

		return result;
	}
	bool PropertiesPanel::drawDragFloat3(str label, vec3& value, vec3 resetValue) {
		bool result = false;

		ImGuiIO& io = ImGui::GetIO();
		ImGuiStyle& style = ImGui::GetStyle();

		f32 lineHeight = io.Fonts->Fonts[0]->FontSize + style.FramePadding.y * 2.0f;
		ImVec2 buttonSize = { lineHeight, lineHeight };

		ImGui::PushID(label.c_str());

		if (ImGui::BeginTable("Vec3Table", 2)) {

			// Column 0: The Label
			ImGui::TableNextColumn();
			ImGui::AlignTextToFramePadding();
			ImGui::TextUnformatted(label.c_str());

			// Column 1: The XYZ controllers

			//--- X ---
			ImGui::TableNextColumn();
			ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.886f, 0.357f, 0.357f, 1.0f));
			ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.925f, 0.416f, 0.416f, 1.0f));
			ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImVec4(0.729f, 0.290f, 0.290f, 1.0f));
			if (ImGui::Button("X", buttonSize)) {
				value.x = resetValue.x;
			}
			ImGui::PopStyleColor(3);
			ImGui::SameLine(0.0f, 2.0f);
			result |= ImGui::DragFloat("##X", &value.x, 0.1f, 0.0f, 0.0f, "%.2f");

			ImGui::TableNextRow();
			ImGui::TableNextColumn();

			//--- Y ---
			ImGui::TableNextColumn();
			ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.298f, 0.686f, 0.314f, 1.0f));
			ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.373f, 0.784f, 0.380f, 1.0f));
			ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImVec4(0.247f, 0.557f, 0.259f, 1.0f));
			if (ImGui::Button("Y", buttonSize)) {
				value.y = resetValue.y;
			}
			ImGui::PopStyleColor(3);
			ImGui::SameLine(0.0f, 2.0f);
			result |= ImGui::DragFloat("##Y", &value.y, 0.1f, 0.0f, 0.0f, "%.2f");

			ImGui::TableNextRow();
			ImGui::TableNextColumn();

			//--- Z ---
			ImGui::TableNextColumn();
			ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.302f, 0.651f, 0.722f, 1.0f));
			ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.353f, 0.745f, 0.824f, 1.0f));
			ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImVec4(0.243f, 0.545f, 0.600f, 1.0f));
			if (ImGui::Button("Z", buttonSize)) {
				value.z = resetValue.z;
			}
			ImGui::PopStyleColor(3);
			ImGui::SameLine(0.0f, 2.0f);
			result |= ImGui::DragFloat("##Z", &value.z, 0.1f, 0.0f, 0.0f, "%.2f");

			// End Table
			ImGui::EndTable();
		}

		// The end
		ImGui::PopID();

		return result;
	}

} // MK