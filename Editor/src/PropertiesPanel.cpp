#include <Editor.hpp>
#include <PropertiesPanel.hpp>
#include <ContentBrowserPanel.hpp>

namespace mk {

	PropertiesPanel::PropertiesPanel(EditorContext *context)
		: EditorPanel(context) {}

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

							str btnLabel = std::format(" ###{}", k);
							if (ImGui::Button(btnLabel.c_str())) {
								edtMaterial = v.material;
								ImGui::OpenPopup("MaterialEditPopup");
							}
						}
					}

					// draw material edit popup
					if (ImGui::BeginPopup("MaterialEditPopup")) {

						// get material
						AssetView view = AssetManager::getView(edtMaterial);
						Ref<Material> mat = std::dynamic_pointer_cast<Material>(view.asset);
						const char* matPath = view.metadata.path.filename().string().c_str();

						// draw material stuff
						if (ImGui::BeginChild("MaterialEditWindow", ImVec2(320, 420))) {

							ImGui::Text("Edit Material: '%s'", matPath);
							ImGui::Separator();
							ImGui::Spacing();

							if (mat) {
								
								drawDragFloat("reflectance",	mat->reflectance,		0.0f, 0.0f, 1.0f);
								drawDragFloat("opacity",		mat->opacity,			1.0f, 0.0f, 1.0f);
								drawDragFloat("specularPower",	mat->specularPower,		32.0f, 1.0f, 256.0f);
								drawDragFloat("IOR",			mat->IOR,				1.0f);
								ImGui::Spacing();
								
								drawDragFloat("bumpIntensity",	mat->bumpIntensity,		1.0f);
								drawDragFloat("specularScale",	mat->specularScale,		1.0f);
								drawDragFloat("alphaThreshold",	mat->alphaThreshold,	0.0f, 0.0f, 1.0f);
								ImGui::Spacing();
								
		
								vec3 v0 = mat->ambientColor;
								vec3 v1 = mat->emissiveColor;
								vec3 v2 = mat->diffuseColor;
								vec3 v3 = mat->specularColor;
		
								if (drawColorPicker3("ambient",		v0)) mat->ambientColor	= vec4(v0, 0.0f);
								if (drawColorPicker3("emissive",	v1)) mat->emissiveColor	= vec4(v1, 0.0f);
								if (drawColorPicker3("diffuse",		v2)) mat->diffuseColor	= vec4(v2, 0.0f);
								if (drawColorPicker3("specular",	v3)) mat->specularColor = vec4(v3, 0.0f);

							}

							ImGui::EndChild();
						}

						// close popup
						ImGui::EndPopup();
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
					ImGui::Text("Select a compoenent");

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
	


	bool PropertiesPanel::drawColorPicker3(str label, vec3& value) {
		bool result = false;

		ImGuiIO &io = ImGui::GetIO();
		ImGuiStyle &style = ImGui::GetStyle();

		f32 lineHeight = io.Fonts->Fonts[0]->FontSize + style.FramePadding.y * 2.0f;
		ImVec2 buttonSize = { lineHeight, lineHeight };

		ImGui::PushID(label.c_str());
		if (ImGui::BeginTable("ColorPicker3Table", 2)) {

			// Column 0: The Label
			ImGui::TableNextColumn();
			ImGui::AlignTextToFramePadding();
			ImGui::TextUnformatted(label.c_str());

			// Column 1: The DropDown
			ImGui::TableNextColumn();
			result = ImGui::ColorEdit3("###ColorPicker3", glm::value_ptr(value));

			// End Table
			ImGui::EndTable();
		}
		ImGui::PopID();

		return result;
	}
	bool PropertiesPanel::drawColorPicker4(str label, vec4& value) {
		bool result = false;

		ImGuiIO &io = ImGui::GetIO();
		ImGuiStyle &style = ImGui::GetStyle();

		f32 lineHeight = io.Fonts->Fonts[0]->FontSize + style.FramePadding.y * 2.0f;
		ImVec2 buttonSize = { lineHeight, lineHeight };

		ImGui::PushID(label.c_str());
		if (ImGui::BeginTable("ColorPicker4Table", 2)) {

			// Column 0: The Label
			ImGui::TableNextColumn();
			ImGui::AlignTextToFramePadding();
			ImGui::TextUnformatted(label.c_str());

			// Column 1: The DropDown
			ImGui::TableNextColumn();
			result = ImGui::ColorEdit4("###ColorPicker4", glm::value_ptr(value));

			// End Table
			ImGui::EndTable();
		}
		ImGui::PopID();

		return result;
	}
	bool PropertiesPanel::drawDropDown(str label, std::span<str> list, u64& selection, std::function<void()> func) {
		bool result = false;

		ImGuiIO &io = ImGui::GetIO();
		ImGuiStyle &style = ImGui::GetStyle();

		f32 lineHeight = io.Fonts->Fonts[0]->FontSize + style.FramePadding.y * 2.0f;
		ImVec2 buttonSize = { lineHeight, lineHeight };

		ImGui::PushID(label.c_str());
		if (ImGui::BeginTable("DropDownTable", 2)) {

			// Column 0: The Label
			ImGui::TableNextColumn();
			ImGui::AlignTextToFramePadding();
			ImGui::TextUnformatted(label.c_str());

			// Column 1: The DropDown
			ImGui::TableNextColumn();

			if (ImGui::BeginCombo("###ComboBox", (*(list.begin() + selection)).c_str())) {
				for (u64 i = 0; i < list.size(); i++) {
					const bool isSelected = (i == selection);
					if (ImGui::Selectable(list[i].c_str(), isSelected)) {
						selection = i;
						result = true;
					}
					if (isSelected) ImGui::SetItemDefaultFocus();
				}
				ImGui::EndCombo();
			}

			// End Table
			ImGui::EndTable();
		}
		ImGui::PopID();

		return result;
	}
	bool PropertiesPanel::drawTextEdit(str label, str& value) {
		bool result = false;

		ImGuiIO &io = ImGui::GetIO();
		ImGuiStyle &style = ImGui::GetStyle();

		f32 lineHeight = io.Fonts->Fonts[0]->FontSize + style.FramePadding.y * 2.0f;
		ImVec2 buttonSize = { lineHeight, lineHeight };

		ImGui::PushID(label.c_str());
		if (ImGui::BeginTable("TextEditTable", 2)) {

			// Column 0: The Label
			ImGui::TableNextColumn();
			ImGui::AlignTextToFramePadding();
			ImGui::TextUnformatted(label.c_str());

			// Column 1: The Text Edit
			ImGui::TableNextColumn();

			char buf[256];
			memset(buf, 0, sizeof(buf));
			strcpy_s(buf, sizeof(buf), value.c_str());

			if (ImGui::InputText("###TextEdit", buf, sizeof(buf))) {
				value = str(buf);
				result = true;
			}

			// End Table
			ImGui::EndTable();
		}
		ImGui::PopID();

		return result;
	}
	bool PropertiesPanel::drawCheckBox(str label, bool &value) {
		bool result = false;

		ImGuiIO &io = ImGui::GetIO();
		ImGuiStyle &style = ImGui::GetStyle();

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
			if (ImGui::Checkbox("##CheckBox", &value))
				result = true;

			// End Table
			ImGui::EndTable();
		}
		ImGui::PopID();

		return result;
		}
	bool PropertiesPanel::drawDragFloat(str label, f32 &value, f32 resetValue, f32 min, f32 max) {
		bool result = false;

		ImGuiIO &io = ImGui::GetIO();
		ImGuiStyle &style = ImGui::GetStyle();

		f32 lineHeight = io.Fonts->Fonts[0]->FontSize + style.FramePadding.y * 2.0f;
		ImVec2 buttonSize = { lineHeight, lineHeight };

		ImGui::PushID(label.c_str());

		if (ImGui::BeginTable("DragFloatTable", 2)) {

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
			result = result |= ImGui::DragFloat("##X", &value, 0.1f, min, max, "%.3f");

			// End Table
			ImGui::EndTable();
		}

		ImGui::PopID();

		return result;
	}
	bool PropertiesPanel::drawDragFloat3(str label, vec3 &value, vec3 resetValue) {
		bool result = false;

		ImGuiIO &io = ImGui::GetIO();
		ImGuiStyle &style = ImGui::GetStyle();

		f32 lineHeight = io.Fonts->Fonts[0]->FontSize + style.FramePadding.y * 2.0f;
		ImVec2 buttonSize = { lineHeight, lineHeight };

		ImGui::PushID(label.c_str());

		if (ImGui::BeginTable("DragFloat3Table", 2)) {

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

} // mk