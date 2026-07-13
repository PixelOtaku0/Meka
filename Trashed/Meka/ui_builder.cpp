#include <ui_builder.hpp>

#include <input.hpp>

#include <font.hpp>
#include <texture.hpp>

namespace MK::UI {

	// Asset handles
	static AssetHandle WhiteTexture = {};

	UIFrame::UIFrame() {
		WhiteTexture = AssetManager::getHandle("white");
		addTexture(AssetManager::getTexture(WhiteTexture)->getID());
	}

	bool UIFrame::addTexture(u32 texID) {
		if (texCnt < 16) textures[texCnt++] = texID;
		return false;
	}

	// UI
	UIContext::UIContext() {
		m_box = MakeRef<UI::BoxWidget>();
	}
	void UIContext::beginFrame(const Rect& rect) {
		m_proj = glm::ortho(0.0f, rect.size.x, rect.size.y, 0.0f);
		m_box->rect = rect;
		m_stack.push_back(m_box.get());
	}
	void UIContext::endFrame() {
		m_stack.pop_back();

		if (!m_stack.empty()) {
			std::cout << "\033[31mYou forgot a 'UIContext::end()' somewhere!\033[0m\n";
			return;
		}

		frames.emplace_back();

		m_box->layout(m_box->rect);
		m_box->build((*this), m_proj);
		for (auto& cmd : overlayDrawCmds) cmd(*this);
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
	bool UIContext::quad(const Rect& rect, const Widget::Style& style) {
		Ref<UI::PanelWidget> widget = MakeRef<UI::PanelWidget>();

		widget->texID = 1; // AssetManager::getTexture(WhiteTexture)->getID();
		widget->rect = rect;
		widget->style = style;
		widget->mode = Widget::LayoutMode::ABSOLUTE;

		m_stack.back()->children.push_back(widget);
		return true;
	}
	bool UIContext::panel(const Widget::Style& style) {
		Ref<UI::PanelWidget> widget = MakeRef<UI::PanelWidget>();

		widget->texID = AssetManager::getTexture(WhiteTexture)->getID();
		widget->style = style;

		m_stack.back()->children.push_back(widget);
		m_stack.push_back(widget.get());
		return true;
	}
	bool UIContext::overlay(const Rect& rect, const Widget::Style& style) {
		Ref<UI::PanelWidget> widget = MakeRef<UI::PanelWidget>();


		widget->texID = AssetManager::getTexture(WhiteTexture)->getID();
		widget->rect = rect;
		widget->style = style;
		widget->mode = Widget::LayoutMode::ABSOLUTE;

		m_stack.back()->children.push_back(widget);
		m_stack.push_back(widget.get());
		return true;
	}
	bool UIContext::image(const Rect& rect, AssetHandle texHandle, const vec2& uv0, const vec2& uv1, const Widget::Style& style) {
		if (!texHandle) return false;

		Ref<UI::PanelWidget> widget = MakeRef<UI::PanelWidget>();

		widget->texID = AssetManager::getTexture(texHandle)->getID();
		widget->uv0 = uv0;
		widget->uv1 = uv1;
		widget->rect = rect;
		widget->style = style;
		widget->mode = Widget::LayoutMode::ABSOLUTE;

		m_stack.back()->children.push_back(widget);
		return true;
	}
	bool UIContext::texture(const Rect& rect, u32 texID, const vec2& uv0, const vec2& uv1, const Widget::Style& style) {
		if (texID == 0) return false;

		Ref<UI::PanelWidget> widget = MakeRef<UI::PanelWidget>();

		widget->texID = texID;
		widget->uv0 = uv0;
		widget->uv1 = uv1;
		widget->rect = rect;
		widget->style = style;
		widget->mode = Widget::LayoutMode::ABSOLUTE;

		m_stack.back()->children.push_back(widget);
		return true;
	}
	bool UIContext::button(const Rect& rect, const Widget::Style& style) {

		// Is the mouse hovering over the rect?
		ivec2 mpos = Input::GetMousePos();
		bool hovered = (rect.pos.x <= mpos.x && mpos.x <= (rect.pos.x + rect.size.x) && rect.pos.y <= mpos.y && mpos.y <= (rect.pos.y + rect.size.y)) ? true : false;
		bool active = hovered && Input::IsMouseJustPressed(MOUSE_BUTTON_LEFT);

		Widget::Style s = {};
		s.rounding = style.rounding;
		s.color = style.color * vec4(0.7f, 0.7f, 0.7f, 1.0f);

		if (hovered && !active) {
			s.color = style.color;
		}
		else if (hovered && active) {
			s.color = style.color * vec4(0.3f, 0.3f, 0.3f, 1.0f);
		}

		quad(rect, s);
		return active;
	}
	bool UIContext::text(AssetHandle fontHandle, const str& Text, const vec2& pos, const Widget::Style& style) {
		if (!fontHandle) return false;

		Ref<UI::TextWidget> widget = MakeRef<UI::TextWidget>();

		widget->texID = AssetManager::getTexture(AssetManager::getFont(fontHandle)->getAtlasHandle())->getID();		// TODO: fix this, like just change the entire API
		widget->rect = { pos.x, pos.y, 0.0f, 0.0f };
		widget->fontID = fontHandle;
		widget->text = Text;
		widget->style = style;
		widget->mode = Widget::LayoutMode::ABSOLUTE;

		m_stack.back()->children.push_back(widget);
		return true;
	}
	void UIContext::end() {
		m_stack.pop_back();
	}

} // UI