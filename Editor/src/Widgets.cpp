#include <Widgets.hpp>

namespace mk {

	// start a 2 column ImGui table with a constant ratio between the two column widths
	static inline bool Begin2ColTable(const char* id, ImGuiTableFlags flags = 0) {

		// begin a table
		ImGuiTableFlags tableFlags = ImGuiTableFlags_SizingStretchProp | flags;
		if (ImGui::BeginTable(id, 2, tableFlags)) {

			// set the column sizes
			ImGui::TableSetupColumn("##column1", ImGuiTableColumnFlags_WidthStretch, 0.35f);
			ImGui::TableSetupColumn("##column2", ImGuiTableColumnFlags_WidthStretch, 0.65f);

			return true;
		}
		return false;
	}

	static inline bool EndTable() {
		ImGui::EndTable();
	}

    
	bool drawColorPicker3(str label, vec3& value) {
		bool result = false;

		ImGuiIO &io = ImGui::GetIO();
		ImGuiStyle &style = ImGui::GetStyle();

		f32 lineHeight = io.Fonts->Fonts[0]->FontSize + style.FramePadding.y * 2.0f;
		ImVec2 buttonSize = { lineHeight, lineHeight };

		ImGui::PushID(label.c_str());
		if (Begin2ColTable("ColorPicker3Table")) {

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
		// println("calling TreePop in {} at {}", __FILE__, __LINE__);
		ImGui::PopID();

		return result;
	}
	bool drawColorPicker4(str label, vec4& value) {
		bool result = false;

		ImGuiIO &io = ImGui::GetIO();
		ImGuiStyle &style = ImGui::GetStyle();

		f32 lineHeight = io.Fonts->Fonts[0]->FontSize + style.FramePadding.y * 2.0f;
		ImVec2 buttonSize = { lineHeight, lineHeight };

		ImGui::PushID(label.c_str());
		if (Begin2ColTable("ColorPicker4Table")) {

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

		// println("calling TreePop in {} at {}", __FILE__, __LINE__);
		ImGui::PopID();

		return result;
	}

	bool drawDropDown(str label, std::span<str> list, u64& selection, std::function<void()> func) {
		bool result = false;

		ImGuiIO &io = ImGui::GetIO();
		ImGuiStyle &style = ImGui::GetStyle();

		f32 lineHeight = io.Fonts->Fonts[0]->FontSize + style.FramePadding.y * 2.0f;
		ImVec2 buttonSize = { lineHeight, lineHeight };

		ImGui::PushID(label.c_str());
		if (Begin2ColTable("DropDownTable")) {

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

		// println("calling TreePop in {} at {}", __FILE__, __LINE__);
		ImGui::PopID();

		return result;
	}
	bool drawTextEdit(str label, str& value) {
		bool result = false;

		ImGuiIO &io = ImGui::GetIO();
		ImGuiStyle &style = ImGui::GetStyle();

		f32 lineHeight = io.Fonts->Fonts[0]->FontSize + style.FramePadding.y * 2.0f;
		ImVec2 buttonSize = { lineHeight, lineHeight };

		ImGui::PushID(label.c_str());
		if (Begin2ColTable("TextEditTable")) {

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

		// println("calling TreePop in {} at {}", __FILE__, __LINE__);
		ImGui::PopID();

		return result;
	}
	bool drawCheckBox(str label, bool &value) {
		bool result = false;

		ImGuiIO &io = ImGui::GetIO();
		ImGuiStyle &style = ImGui::GetStyle();

		f32 lineHeight = io.Fonts->Fonts[0]->FontSize + style.FramePadding.y * 2.0f;
		ImVec2 buttonSize = { lineHeight, lineHeight };

		ImGui::PushID(label.c_str());
		if (Begin2ColTable("CheckBoxTable")) {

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

		// println("calling TreePop in {} at {}", __FILE__, __LINE__);
		ImGui::PopID();

		return result;
		}
	bool drawDragFloat(str label, f32 &value, f32 resetValue, f32 min, f32 max) {
		bool result = false;

		ImGuiIO &io = ImGui::GetIO();
		ImGuiStyle &style = ImGui::GetStyle();

		f32 lineHeight = io.Fonts->Fonts[0]->FontSize + style.FramePadding.y * 2.0f;
		ImVec2 buttonSize = { lineHeight, lineHeight };

		ImGui::PushID(label.c_str());

		if (Begin2ColTable("DragFloatTable")) {

			// Column 0: The Label
			ImGui::TableNextColumn();
			ImGui::AlignTextToFramePadding();
			ImGui::TextUnformatted(label.c_str());

			// Column 1: The XYZ controllers
			ImGui::TableNextColumn();

			if (ImGui::Button("##Reset", buttonSize)) {
				value = resetValue;
				result = true;
			}
			ImGui::SameLine(0.0f, 2.0f);

			result = result |= ImGui::DragFloat("##X", &value, (max == min ? 0.1f : fabs(max - min) / 10.0f), min, max, "%.3f");

			// End Table
			ImGui::EndTable();
		}

		// println("calling TreePop in {} at {}", __FILE__, __LINE__);
		ImGui::PopID();

		return result;
	}
	bool drawDragFloat3(str label, vec3 &value, vec3 resetValue) {
		bool result = false;

		ImGuiIO &io = ImGui::GetIO();
		ImGuiStyle &style = ImGui::GetStyle();

		f32 lineHeight = io.Fonts->Fonts[0]->FontSize + style.FramePadding.y * 2.0f;
		ImVec2 buttonSize = { lineHeight, lineHeight };

		ImGui::PushID(label.c_str());

		if (Begin2ColTable("DragFloat3Table")) {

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
				result = true;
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
				result = true;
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
				result = true;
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