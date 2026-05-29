#pragma once

#include <Meka/Meka.hpp>
#include "EditorPanel.hpp"

namespace MK {

	class EditorCamController;

	class Viewport : public EditorPanel {
	public:
		Viewport(EditorContext* context);

		void draw(EditorCamController& camController);
		void bind();
		void unbind();

		ivec2 getSize();
		ivec2 getMinBound();
		ivec2 getMaxBound();

		FrameBuffer& getFrameBuffer();

	private:
		ivec2 m_minBound = { 0, 0 };
		ivec2 m_maxBound = { 0, 0 };
		FrameBuffer m_frameBuffer = {};
	};

} // MK