#pragma once

#include <Meka/Meka.hpp>

namespace mk {

	enum class EditorTheme : u8 {

		CLASSIC,
		DARK,
		LIGHT,
		CHERRY,
		ENEMY_MOUSE,
		SPACE_COFFEE,
		
		DEFAULT = CLASSIC,
	};

	void setTheme(EditorTheme theme = EditorTheme::DEFAULT);

} // mk