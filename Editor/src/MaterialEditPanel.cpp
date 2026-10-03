#include <MaterialEditPanel.hpp>
#include <Editor.hpp>
#include <Widgets.hpp>
#include <imgui.h>

namespace mk {
	

	void MaterialEditPanelDraw(EditorContext* context) {
		
		if (ImGui::IsWindowHovered()) context->focused = Panel::MaterialEdit;

        if (!context->selectedMaterial) {
            ImGui::Text("Select a material");
			ImGui::Separator();
            return;
        }

		// get material
		AssetView view = AssetManager::getView(context->selectedMaterial);
		Ref<Material> mat = std::dynamic_pointer_cast<Material>(view.asset);
		const char* matPath = view.metadata.path.filename().string().c_str();
        
		ImGui::Text("Edit Material: '%s'", matPath);
		ImGui::Separator();
		ImGui::Spacing();
		
		if (mat) {

			drawDragFloat("metallic",		mat->metallic,			0.0f, 0.0f, 1.0f);
			drawDragFloat("roughness",		mat->roughness,			0.5f, 0.0f, 1.0f);
			drawDragFloat("IOR",			mat->IOR,				1.5f, 1.0f, 10.0f);
			drawDragFloat("opacity",		mat->opacity,			1.0f, 0.0f, 1.0f);
			drawDragFloat("alphaThreshold",	mat->alphaThreshold,	0.0f, 0.0f, 1.0f);
			ImGui::Spacing();
				
			vec3 v0 = mat->albedoColor;
			vec3 v1 = mat->emissiveColor;
			if (drawColorPicker3("ambient",		v0)) mat->albedoColor = vec4(v0, 0.0f);
			if (drawColorPicker3("emissive",	v1)) mat->emissiveColor	= vec4(v1, 0.0f);
        }
    }

} // mk