#include <ui/ui_widgets.hpp>
#include <ui/ui_builder.hpp>

namespace MK::UI {

	void Widget::layout(const Rect& r) {
		this->rect = r;

		// give the children the entire rect by default unless if they have their own rect, otherwise just put the rect in th eright position.
		for (auto& child : this->children) {
			switch (child->mode) {
			case LayoutMode::FLOW:
				child->layout(r);
				break;

			case LayoutMode::ABSOLUTE:

				// the child's dimensions will remain untouched but the position will be made relative to the parent.
				child->layout({
					r.pos.x + child->rect.pos.x,
					r.pos.y + child->rect.pos.y,
					child->rect.size.x,
					child->rect.size.y
					});
				break;

			default:
				break;
			}
		}
	}
	void Widget::build(UIFrame& frame, mat4 proj) {
		for (auto& child : children) {
			child->build(frame, proj);
		}
	}


	// Widgets

	//===> Panel
	PanelWidget::PanelWidget() {
		this->type = Type::PANEL;
	}
	void PanelWidget::build(UIFrame& frame, mat4 proj) {

		// Rename stuff
		f32 x = rect.pos.x, y = rect.pos.y, w = rect.size.x, h = rect.size.y;

		// The Add Widget Cmd.
		auto addWidget = [=](UIFrame& frame) {

			// transform vertices
			vec3 v0 = vec3(proj * vec4(x + 0, y + 0, 0.0f, 1.0f));
			vec3 v1 = vec3(proj * vec4(x + w, y + 0, 0.0f, 1.0f));
			vec3 v2 = vec3(proj * vec4(x + w, y + h, 0.0f, 1.0f));
			vec3 v3 = vec3(proj * vec4(x + 0, y + h, 0.0f, 1.0f));

			// Add the vertices.
			frame.vertices[frame.vertCnt++] = { { v0.x, v0.y }, { 0.0f, 1.0f }, { color.x, color.y, color.z } };
			frame.vertices[frame.vertCnt++] = { { v1.x, v1.y }, { 1.0f, 1.0f }, { color.x, color.y, color.z } };
			frame.vertices[frame.vertCnt++] = { { v2.x, v2.y }, { 1.0f, 0.0f }, { color.x, color.y, color.z } };
			frame.vertices[frame.vertCnt++] = { { v3.x, v3.y }, { 0.0f, 0.0f }, { color.x, color.y, color.z } };

			// Add indices.
			frame.indices[frame.indexCnt++] = (frame.quadCnt * 4) + 0;
			frame.indices[frame.indexCnt++] = (frame.quadCnt * 4) + 1;
			frame.indices[frame.indexCnt++] = (frame.quadCnt * 4) + 2;

			frame.indices[frame.indexCnt++] = (frame.quadCnt * 4) + 2;
			frame.indices[frame.indexCnt++] = (frame.quadCnt * 4) + 3;
			frame.indices[frame.indexCnt++] = (frame.quadCnt * 4) + 0;

			// Increment the quad Count.
			frame.quadCnt += 1;
		};

		// Determine whether or not we should delay addition.
		if (mode == Widget::LayoutMode::FLOW) {
			addWidget(frame);
		}
		else {
			frame.overlayDrawCmds.push_back(addWidget);
		}

		// Call build on children
		for (auto& child : children) {
			child->build(frame, proj);
		}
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

		// Get the number of flowing children.
		i32 flowingChildCnt = 0;
		for (auto& child : children) {
			if (child->mode == Widget::LayoutMode::FLOW) {
				flowingChildCnt++;
			}
		}

		// give the children a horizontal portion of the rect.
		f32 cWidth = r.size.x / (f32)flowingChildCnt;

		// call the children's layout methods.
		f32 currentX = r.pos.x;
		for (auto& child : children) {
			switch (child->mode) {
			case LayoutMode::FLOW:

				// calculate the new child's rect based on the number of children the parent has.
				child->layout({
					currentX,
					r.pos.y,
					cWidth,
					r.size.y
					});

				// move to the next target position.
				currentX += cWidth;

				break;

			case LayoutMode::ABSOLUTE:

				// the child's dimensions will remain untouched but the position will be made relative to the parent.
				child->layout({
					r.pos.x + child->rect.pos.x,
					r.pos.y + child->rect.pos.y,
					child->rect.size.x,
					child->rect.size.y
					});

				break;

			default:
				break;
			}
		}
	}

	//===> VBox
	VBoxWidget::VBoxWidget() {
		this->type = Type::VBOX;
	}
	void VBoxWidget::layout(const Rect& r) {
		this->rect = r;

		// Get the number of flowing children.
		i32 flowingChildCnt = 0;
		for (auto& child : children) {
			if (child->mode == Widget::LayoutMode::FLOW) {
				flowingChildCnt++;
			}
		}

		// give the children a vertical portion of the rect.
		f32 cHeight = r.size.y / (f32)flowingChildCnt;

		// call the children's layout methods.
		f32 currentY = r.pos.y;
		for (auto& child : children) {
			switch (child->mode) {
			case LayoutMode::FLOW:

				// calculate the new child's rect based on the number of children the parent has.
				child->layout({
					r.pos.x,
					currentY,
					r.size.x,
					cHeight
				});

				// move to the next target position.
				currentY += cHeight;

				break;

			case LayoutMode::ABSOLUTE:

				// the child's dimensions will remain untouched but the position will be made relative to the parent.
				child->layout({
					r.pos.x + child->rect.pos.x,
					r.pos.y + child->rect.pos.y,
					child->rect.size.x,
					child->rect.size.y
				});
				break;
			
			default:
				break;
			}
		}
	}
} // MK::UI