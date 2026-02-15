#include <ui/ui_widgets.hpp>
#include <ui/ui_builder.hpp>

namespace MK {

	// UI
	UIContext::UIContext() {
		m_box = MakeRef<UI::BoxWidget>();
	}
	void UIContext::beginFrame() {
		m_stack.push_back(m_box.get());
	}
	void UIContext::endFrame() {
		m_stack.pop_back();

		if (!m_stack.empty()) std::cout << "\033[31mMissing 'UIContext::end()' !\033[0m\n";
		std::cout << "\033[32mBuilding layout ...\033[0m\n";

		m_box->layout({ 0.0f, 0.0f, 100.0f, 100.0f });

		UI::UIFrame f = {};
		m_box->build(f);

		std::cout << "Building complete:\n";
		std::cout << "Quad count: " << f.quadCnt << std::endl;
		std::cout << "Vert count: " << f.vertCnt << std::endl;
		std::cout << "Index count: " << f.indexCnt << std::endl;
	}

	void UIContext::vbox() {
		Ref<UI::VBoxWidget> widget = MakeRef<UI::VBoxWidget>();
		m_stack.back()->children.push_back(widget);
		m_stack.push_back(widget.get());
	}
	void UIContext::hbox() {
		Ref<UI::HBoxWidget> widget = MakeRef<UI::HBoxWidget>();
		m_stack.back()->children.push_back(widget);
		m_stack.push_back(widget.get());
	}
	void UIContext::panel(const vec3& color) {
		Ref<UI::PanelWidget> widget = MakeRef<UI::PanelWidget>();
		widget->color = color;
		m_stack.back()->children.push_back(widget);
	}
	void UIContext::end() {
		m_stack.pop_back();
	}

} // UI