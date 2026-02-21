#include <ui/ui_widgets.hpp>
#include <ui/ui_builder.hpp>
#include <assets.hpp>

namespace MK::UI {

	// UI
	UIContext::UIContext() {
		m_box = MakeRef<UI::BoxWidget>();
	}
	void UIContext::beginFrame(const Rect& rect) {
		m_proj = glm::ortho(0.0f, rect.size.x, rect.size.y, 0.0f);
		m_box->rect = rect;
		m_stack.push_back(m_box.get());
	}
	void UIContext::endFrame(UI::UIFrame& frame) {
		m_stack.pop_back();

		if (!m_stack.empty()) {
			std::cout << "\033[31mYou forgot a 'UIContext::end()' somewhere!\033[0m\n";
			return;
		}

		// Build the mesh.
		frame.textures[0] = AssetManager::getTexture("White")->id;
		// frame.textures[1] = AssetManager::getFont("JBM")->getAtlasTexture()->id;

		m_box->layout(m_box->rect);
		m_box->build(frame, m_proj);
		for (auto& cmd : frame.overlayDrawCmds) {
			cmd(frame);
		}
	}

	bool UIContext::vbox() {
		Ref<UI::VBoxWidget> widget = MakeRef<UI::VBoxWidget>();
		m_stack.back()->children.push_back(widget);
		m_stack.push_back(widget.get());
		return true;
	}
	bool UIContext::hbox() {
		Ref<UI::HBoxWidget> widget = MakeRef<UI::HBoxWidget>();
		m_stack.back()->children.push_back(widget);
		m_stack.push_back(widget.get());
		return true;
	}
	bool UIContext::quad(const Rect& rect, const vec4& color) {
		Ref<UI::PanelWidget> widget = MakeRef<UI::PanelWidget>();

		widget->rect = rect;
		widget->color = color;
		widget->mode = Widget::LayoutMode::ABSOLUTE;

		m_stack.back()->children.push_back(widget);
		return true;
	}
	bool UIContext::panel(const vec4& color) {
		Ref<UI::PanelWidget> widget = MakeRef<UI::PanelWidget>();

		widget->color = color;

		m_stack.back()->children.push_back(widget);
		m_stack.push_back(widget.get());
		return true;
	}
	bool UIContext::overlay(const Rect& rect, const vec4& color) {
		Ref<UI::PanelWidget> widget = MakeRef<UI::PanelWidget>();

		widget->rect = rect;
		widget->color = color;
		widget->mode = Widget::LayoutMode::ABSOLUTE;

		m_stack.back()->children.push_back(widget);
		m_stack.push_back(widget.get());
		return true;
	}
	bool UIContext::image(const Rect& rect, i32 texID, const vec2& uv0, const vec2& uv1, const vec4& color) {
		Ref<UI::PanelWidget> widget = MakeRef<UI::PanelWidget>();

		widget->uv0 = uv0;
		widget->uv1 = uv1;
		widget->rect = rect;
		widget->color = color;
		widget->mode = Widget::LayoutMode::ABSOLUTE;

		m_stack.back()->children.push_back(widget);
		return true;
	}
	bool UIContext::text(const str& font, const str& Text, const vec2& pos, const vec4& color) {
		Ref<UI::TextWidget> widget = MakeRef<UI::TextWidget>();

		widget->rect = { pos.x, pos.y, 0.0f, 0.0f };
		widget->fontID = font;
		widget->text = Text;
		widget->color = color;
		widget->mode = Widget::LayoutMode::ABSOLUTE;

		m_stack.back()->children.push_back(widget);
		return true;
	}
	void UIContext::end() {
		m_stack.pop_back();
	}

} // UI