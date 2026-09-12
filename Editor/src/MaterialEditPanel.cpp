#include <MaterialEditPanel.hpp>
#include <Editor.hpp>
#include <Widgets.hpp>
#include <imgui.h>

namespace mk {
    
	MaterialEditPanel::MaterialEditPanel(EditorContext* context) : EditorPanel(context) {}

	void MaterialEditPanel::draw() {
		if (ImGui::Begin("Material Edit Panel")) {
            
			if (ImGui::IsWindowHovered())
				m_context->focused = Panel::MaterialEdit;

            if (!m_context->selectedMaterial) {
                ImGui::Text("No Material Selected");
                ImGui::End();
                return;
            }

			// get material
			AssetView view = AssetManager::getView(m_context->selectedMaterial);
			Ref<Material> mat = std::dynamic_pointer_cast<Material>(view.asset);
			const char* matPath = view.metadata.path.filename().string().c_str();
            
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

		}
        ImGui::End();
    }

} // mk