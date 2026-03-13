#include <ui_widgets.hpp>
#include <ui_builder.hpp>

#include <assets.hpp>
#include <font.hpp>
#include <texture.hpp>

namespace MK::UI {

	void Widget::layout(const Rect& r) {
		this->rect = r;

		// give the children the entire rect by default unless if they have their own rect, otherwise just put the rect in th eright position.
		for (auto& child : this->children) {
			switch (child->mode) {

			// The default mode, where all the widgets are automatically scaled and stuff to fit the given rect.
			case LayoutMode::FLOW:
				child->layout(r);
				break;

			// The mode where a widget is given a specific position and size within its parent, will show up above all the default widgets and won't affect the default mode widget placement.
			case LayoutMode::ABSOLUTE:
				child->layout({ child->rect.pos + r.pos, child->rect.size });
				break;

			default:
				break;
			}
		}
	}
	void Widget::build(UIContext& _ctx, mat4 proj) {
		for (auto& child : children) {
			child->build(_ctx, proj);
		}
	}


	// Widgets

	//===> Panel
	PanelWidget::PanelWidget() {
		this->type = Type::PANEL;
	}
	void PanelWidget::build(UIContext& _ctx, mat4 proj) {

		// Rename stuff
		f32 x = rect.pos.x, y = rect.pos.y, w = rect.size.x, h = rect.size.y;

		// The Add Widget Cmd.
		auto addWidget = [=](UIContext& ctx) {

			// Check for whether or not the current frame has enough space for another quad.
			if ((ctx.frames.back().quadCnt + 1) >= maxUIQuadCnt) ctx.frames.emplace_back();

			// Check if the current texture ID is in the frame's texture ID array.
			i32 Idx = 0;
			bool found = false;

			//===> go through the array of textures inside the frame's texture array.
			for (i32 i = 0; i < 16; i++) {
				if (ctx.frames.back().textures[i] == texID) {
					found = true;
					Idx = i;
					break;
				}
			}

			//===> if the texture ID was not found, add the texture ID to the frame's texture array.
			if (!found) {
				if (ctx.frames.back().texCnt >= 16) ctx.frames.emplace_back();

				Idx = ctx.frames.back().texCnt++;
				ctx.frames.back().textures[Idx] = texID;
			}

			UIFrame& frame = ctx.frames.back();

			// transform vertices
			vec3 v0 = vec3(proj * vec4(x + 0, y + 0, 0.0f, 1.0f));
			vec3 v1 = vec3(proj * vec4(x + w, y + 0, 0.0f, 1.0f));
			vec3 v2 = vec3(proj * vec4(x + w, y + h, 0.0f, 1.0f));
			vec3 v3 = vec3(proj * vec4(x + 0, y + h, 0.0f, 1.0f));

			// Add the vertices.
			frame.vertices[frame.vertCnt++] = { { v0.x, v0.y }, { uv0.x, uv0.y }, { style.color.x, style.color.y, style.color.z, style.color.w }, { x, y, w, h }, (f32)Idx, style.rounding };
			frame.vertices[frame.vertCnt++] = { { v1.x, v1.y }, { uv1.x, uv0.y }, { style.color.x, style.color.y, style.color.z, style.color.w }, { x, y, w, h }, (f32)Idx, style.rounding };
			frame.vertices[frame.vertCnt++] = { { v2.x, v2.y }, { uv1.x, uv1.y }, { style.color.x, style.color.y, style.color.z, style.color.w }, { x, y, w, h }, (f32)Idx, style.rounding };
			frame.vertices[frame.vertCnt++] = { { v3.x, v3.y }, { uv0.x, uv1.y }, { style.color.x, style.color.y, style.color.z, style.color.w }, { x, y, w, h }, (f32)Idx, style.rounding };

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

		// Decide whether or not to delay batching.
		if (mode == Widget::LayoutMode::FLOW) addWidget(_ctx);
		else _ctx.overlayDrawCmds.push_back(addWidget);

		// Call build on children
		for (auto& child : children) {
			child->build(_ctx, proj);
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
				child->layout({ child->rect.pos + r.pos, child->rect.size });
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
				child->layout({ child->rect.pos + r.pos, child->rect.size });
				break;
			
			default:
				break;
			}
		}
	}

	//===> Text
	TextWidget::TextWidget() {
		this->type = Widget::Type::TEXT;
	}
	void TextWidget::build(UIContext& _ctx, mat4 proj) {

		// The Add Widget Cmd.
		auto addWidget = [=](UIContext& ctx) {

			// Get the font.
			Ref<Font> font = AssetManager::getFont(fontID);
			if (!font) {
				std::cout << "\033[31m" << fontID.id << "is not a valid font!\033[0m\n";
				return;
			}
			texID = AssetManager::getTexture(font->getAtlasHandle())->getID();

			// Check for whether or not the current frame has enough space for more quads for each letter.
			if ((ctx.frames.back().quadCnt + text.size()) >= maxUIQuadCnt) ctx.frames.emplace_back();

			// Check if the current texture ID is in the frame's texture ID array.
			i32 Idx = 0;
			bool found = false;

			//===> go through the array of textures inside the frame's texture array.
			for (i32 i = 0; i < 16; i++) {
				if (ctx.frames.back().textures[i] == texID) {
					found = true;
					Idx = i;
					break;
				}
			}

			//===> if the texture ID was not found, add the texture ID to the frame's texture array.
			if (!found) {
				if (ctx.frames.back().texCnt >= 16) ctx.frames.emplace_back();

				Idx = ctx.frames.back().texCnt++;
				ctx.frames.back().textures[Idx] = texID;
			}

			UIFrame& frame = ctx.frames.back();

			// Rename stuff
			vec2 o = { rect.pos.x, rect.pos.y + font->getLineHeight() };		// The glyps origin

			for (char c : text) {

				// special characters
				if (c == '\n') {
					o.x = rect.pos.x;
					o.y += font->getLineHeight();
				}

				// Get the glyph
				Glyph g = font->getGlyph(c);

				f32 x = o.x + g.bearing.x;
				f32 y = o.y - g.bearing.y;

				// transform vertices
				vec3 v0 = vec3(proj * vec4(x + 0       , y + 0       , 0.0f, 1.0f));
				vec3 v1 = vec3(proj * vec4(x + g.size.x, y + 0       , 0.0f, 1.0f));
				vec3 v2 = vec3(proj * vec4(x + g.size.x, y + g.size.y, 0.0f, 1.0f));
				vec3 v3 = vec3(proj * vec4(x + 0       , y + g.size.y, 0.0f, 1.0f));

				// Add the vertices.
				frame.vertices[frame.vertCnt++] = { { v0.x, v0.y }, { g.uv0.x, g.uv0.y }, { style.color.x, style.color.y, style.color.z, style.color.w }, { rect.pos.x, rect.pos.y, g.size.x, g.size.y }, (f32)Idx, 0.0f };
				frame.vertices[frame.vertCnt++] = { { v1.x, v1.y }, { g.uv1.x, g.uv0.y }, { style.color.x, style.color.y, style.color.z, style.color.w }, { rect.pos.x, rect.pos.y, g.size.x, g.size.y }, (f32)Idx, 0.0f };
				frame.vertices[frame.vertCnt++] = { { v2.x, v2.y }, { g.uv1.x, g.uv1.y }, { style.color.x, style.color.y, style.color.z, style.color.w }, { rect.pos.x, rect.pos.y, g.size.x, g.size.y }, (f32)Idx, 0.0f };
				frame.vertices[frame.vertCnt++] = { { v3.x, v3.y }, { g.uv0.x, g.uv1.y }, { style.color.x, style.color.y, style.color.z, style.color.w }, { rect.pos.x, rect.pos.y, g.size.x, g.size.y }, (f32)Idx, 0.0f };

				// Add indices.
				frame.indices[frame.indexCnt++] = (frame.quadCnt * 4) + 0;
				frame.indices[frame.indexCnt++] = (frame.quadCnt * 4) + 1;
				frame.indices[frame.indexCnt++] = (frame.quadCnt * 4) + 2;

				frame.indices[frame.indexCnt++] = (frame.quadCnt * 4) + 2;
				frame.indices[frame.indexCnt++] = (frame.quadCnt * 4) + 3;
				frame.indices[frame.indexCnt++] = (frame.quadCnt * 4) + 0;

				// Increment the quad Count.
				frame.quadCnt += 1;

				// Move to the next position.
				o.x += g.advance;
			}
		};

		_ctx.overlayDrawCmds.push_back(addWidget);

		// Call build on children
		for (auto& child : children) {
			child->build(_ctx, proj);
		}
	}
} // MK::UI