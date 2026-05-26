#pragma once

#include <Meka/Meka.hpp>

namespace MK {

	enum class EditorTheme : u8 {
		DEFAULT
	};

	void setEditorTheme(EditorTheme theme);

} // MK