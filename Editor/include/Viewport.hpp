#pragma once

#include <Meka/Meka.hpp>

namespace MK {

	struct EditorContext;
	class EditorCamController;

	class Viewport {
	public:
		Viewport() = delete;
		Viewport(EditorContext* context);

		~Viewport() = default;
		Viewport(const Viewport&) = delete;
		Viewport& operator=(const Viewport&) = delete;
		Viewport(Viewport&&) noexcept = delete;
		Viewport& operator=(Viewport&&) noexcept = delete;

		void draw(EditorCamController& camController);
		void bind();
		void unbind();

		ivec2 getSize();
		ivec2 getMinBound();
		ivec2 getMaxBound();

		FrameBuffer& getFrameBuffer() { return m_frameBuffer; }

	private:
		ivec2 m_minBound = { 0, 0 };
		ivec2 m_maxBound = { 0, 0 };
		FrameBuffer m_frameBuffer = {};
		EditorContext* m_context = nullptr;
	};

} // MK