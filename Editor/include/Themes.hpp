#pragma once

#include <Meka/Meka.hpp>

namespace mk {

	enum class EditorTheme : u32 {

		CLASSIC,
		DARK,
		LIGHT,
		CHERRY,
		ENEMY_MOUSE,
		SPACE_COFFEE,
		DARK2,
		DRACULA,
		DX9,
		GRAY,
		MOCHA,
		PAPER_AND_INK,
		
		DEFAULT = CLASSIC,
	};

	void setTheme(EditorTheme theme = EditorTheme::DEFAULT);

} // mk