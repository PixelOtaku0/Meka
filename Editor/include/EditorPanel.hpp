#pragma once

namespace MK {

	struct EditorContext;

	class EditorPanel {
	public:
		EditorPanel(EditorContext* context) : m_context(context) {}

		virtual ~EditorPanel() = default;
		EditorPanel(const EditorPanel&) = delete;
		EditorPanel& operator=(const EditorPanel&) = delete;
		EditorPanel(EditorPanel&&) noexcept = delete;
		EditorPanel& operator=(EditorPanel&&) noexcept = delete;

		virtual void draw() {}
		
	protected:
		EditorContext* m_context = nullptr;
	};

} // MK