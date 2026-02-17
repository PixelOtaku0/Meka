#include <ui/ui_widgets.hpp>
#include <ui/ui_builder.hpp>

namespace MK::UI {

	void Widget::layout(const Rect& r) {
		this->rect = r;

		// give the children the entire rect by default.
		for (auto& child : this->children) {
			child->layout(r);
		}
	}
	void Widget::build(UIFrame& frame) {
		for (auto& child : children) {
			child->build(frame);
		}
	}


	// Widgets

	//===> Panel
	PanelWidget::PanelWidget() {
		this->type = Type::PANEL;
	}
	void PanelWidget::build(UIFrame& frame) {

		// Rename stuff
		f32 x = rect.pos.x, y = rect.pos.y, w = rect.size.x, h = rect.size.y;

		// Add the vertices.
		frame.vertices[frame.vertCnt++] = { { x,     y     }, { 0.0f, 1.0f }, { color.x, color.y, color.z } };
		frame.vertices[frame.vertCnt++] = { { x + w, y     }, { 1.0f, 1.0f }, { color.x, color.y, color.z } };
		frame.vertices[frame.vertCnt++] = { { x + w, y + h }, { 1.0f, 0.0f }, { color.x, color.y, color.z } };
		frame.vertices[frame.vertCnt++] = { { x,     y + h }, { 0.0f, 0.0f }, { color.x, color.y, color.z } };

		// Add indices.
		frame.indices[frame.indexCnt++] = (frame.quadCnt * 4) + 0;
		frame.indices[frame.indexCnt++] = (frame.quadCnt * 4) + 1;
		frame.indices[frame.indexCnt++] = (frame.quadCnt * 4) + 2;

		frame.indices[frame.indexCnt++] = (frame.quadCnt * 4) + 2;
		frame.indices[frame.indexCnt++] = (frame.quadCnt * 4) + 3;
		frame.indices[frame.indexCnt++] = (frame.quadCnt * 4) + 0;

		// Increment the quad Count.
		frame.quadCnt += 1;
	}

	//===> Box
	BoxWidget::BoxWidget() {
		this->type = Type::BOX;
	}

	//===> HBox
	HBoxWidget::HBoxWidget() {
		this->type = Type::HBOX;
	}
	void HBoxWidget::layout(const Rect& r) {
		this->rect = r;

		// give the children a horizontal portion of the rect.
		f32 cWidth = r.size.x / children.size();

		for (i32 i = 0; i < children.size(); i++) {
			children[i]->layout({
				r.pos.x + i * cWidth,
				r.pos.y,
				cWidth,
				r.size.y
			});
		}
	}

	//===> VBox
	VBoxWidget::VBoxWidget() {
		this->type = Type::VBOX;
	}
	void VBoxWidget::layout(const Rect& r) {
		this->rect = r;

		// give the children a horizontal portion of the rect.
		f32 cHeight = r.size.y / children.size();

		for (i32 i = 0; i < children.size(); i++) {
			children[i]->layout({
				r.pos.x,
				r.pos.y + i * cHeight,
				r.size.x,
				cHeight
			});
		}
	}

} // MK::UI