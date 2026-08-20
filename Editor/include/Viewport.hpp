#pragma once

#include <Meka/Meka.hpp>
#include "EditorPanel.hpp"

namespace mk {

	class EditorCamController;

	class Viewport : public EditorPanel {
	public:
		Viewport(EditorContext* context);

		void draw(EditorCamController& camController);

		ivec2 getSize();
		ivec2 getMinBound();
		ivec2 getMaxBound();

	private:
		ivec2 m_minBound = { 0, 0 };
		ivec2 m_maxBound = { 0, 0 };
	};

} // mk