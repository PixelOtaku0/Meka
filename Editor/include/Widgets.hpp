#pragma once

#include <Meka/Meka.hpp>
#include <imgui.h>

namespace mk {
    
	bool drawColorPicker3(str label, vec3& value);
	bool drawColorPicker4(str label, vec4& value);

	bool drawDropDown(str label, std::span<str> list, u64& selection, std::function<void()> func = nullptr);
	bool drawTextEdit(str label, str& value);
	bool drawCheckBox(str label, bool& value);
	bool drawDragFloat(str label, f32& value, f32 resetValue = 0.0f, f32 min = 0.0f, f32 max = 0.0f);
	bool drawDragFloat3(str label, vec3& value, vec3 resetValue = vec3(0.0f, 0.0f, 0.0f));

} // mk