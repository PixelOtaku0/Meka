#pragma once

#include <Meka/Meka.hpp>
#include <tiny-gizmo.hpp>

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

	private:
		ivec2 m_size = { 1, 1 };
		FrameBuffer m_frameBuffer = {};
		EditorContext* m_context = nullptr;
	};

} // MK