#include <systems/input.hpp>
#include <Editor.hpp>
#include <Viewport.hpp>
#include <EditorCamera.hpp>

#include <imgui.h>
#include <ImGuizmo.h>

namespace mk {

	static i32 currentTex = 9;

	void ViewportDraw(struct EditorContext* context) {
		ImVec2 tabBarOffset = ImGui::GetCursorPos();

		// update state.
		if (ImGui::IsWindowHovered()) context->focused = Panel::Viewport;

		auto windowSize = ImGui::GetContentRegionAvail();				// The current (new if it has been changed) size of the viewport/window
		auto viewportSize = context->maxBound - context->minBound;		// The cached (old if it has been changed) viewport size

		// update the camera controller if the viewport has changed
		if ((viewportSize.x != windowSize.x || viewportSize.y != windowSize.y) && windowSize.x > 0.0f && windowSize.y > 0.0f) {
			context->camController->updateAspect(context->scene, viewportSize, vec2(windowSize.x, windowSize.y));
		}

		// Renderer textures
		u32 texIDs[10] = {
			Renderer::get()->gBuffer.getColorAttachmentID(0),
			Renderer::get()->gBuffer.getColorAttachmentID(1),
			Renderer::get()->gBuffer.getColorAttachmentID(2),
			Renderer::get()->gBuffer.getColorAttachmentID(3),
			Renderer::get()->gBuffer.getColorAttachmentID(4),
			Renderer::get()->lBuffer.getColorAttachmentID(0),
			Renderer::get()->lBuffer.getColorAttachmentID(1),
			Renderer::get()->pingpongBuffer[0].getColorAttachmentID(0),
			Renderer::get()->pingpongBuffer[1].getColorAttachmentID(0),
			Renderer::get()->outBuffer.getColorAttachmentID(0)
		};


		// Switch between textures. TODO: find a better place to do this
		if (Input::IsKeyJustPressed(KEY_RIGHT)) currentTex = std::min((currentTex + 1), 9);
		if (Input::IsKeyJustPressed(KEY_LEFT)) 	currentTex = std::max((currentTex - 1), 0);


		// draw framebuuffer image onto the viewport.
		ImGui::Image(
			texIDs[currentTex],
			ImVec2(windowSize.x, windowSize.y),
			ImVec2(0, 1),
			ImVec2(1, 0)
		);

		auto mp = ImGui::GetMousePos();		// imgui mouse position, relative to the monitor's topleft
		auto mb = ImGui::GetWindowPos();	// imgui window position, relative to the monitor's topleft

		// set/update the viewport bounds.
		context->minBound = { mb.x + tabBarOffset.x, mb.y + tabBarOffset.y };
		context->maxBound = { mb.x + tabBarOffset.x + windowSize.x, mb.y + tabBarOffset.y + windowSize.y };


		// draw gizmos
		if (!(context->selectedEntity)) {
			context->gizmoTool = GizmoTool::None;
		}
		else if (context->gizmoTool != GizmoTool::None) {

			// set up ImGuizmo
			ImGuizmo::SetOrthographic(false);
			ImGuizmo::SetDrawlist();
			ImGuizmo::SetRect((f32)context->minBound.x, (f32)context->minBound.y, (f32)(context->maxBound.x - context->minBound.x), (f32)(context->maxBound.y - context->minBound.y));

			// get camera view and projection matrices
			mat4 camProj = context->camController->getProj();
			mat4 camView = context->camController->getView();

			// get the transform to be edited
			TransformComponent& T = context->selectedEntity.GetComponent<TransformComponent>();
			mat4 transform = glm::translate(mat4(1.0f), T.position) * glm::toMat4(T.orientation) * glm::scale(mat4(1.0f), T.scale);

			// set up snapping
			bool snap_enabled	= Input::IsKeyJustPressed(KEY_LEFT_CTRL) || Input::IsKeyJustPressed(KEY_RIGHT_CTRL);
			f32 snap_val		= (context->gizmoTool == GizmoTool::Rotate) ? 15.0f : 0.1f;
			f32 snap_vals[3]	= { snap_val, snap_val, snap_val };

			// determine the ImGuizmo::OPERATION to be done based on the 'Tool' and 'Constraint'
			ImGuizmo::OPERATION operation = {};

			switch (context->gizmoTool) {
			case GizmoTool::Translate:	operation = ImGuizmo::OPERATION::TRANSLATE;	break;
			case GizmoTool::Rotate:		operation = ImGuizmo::OPERATION::ROTATE;	break;
			case GizmoTool::Scale:		operation = ImGuizmo::OPERATION::SCALE;		break;
			case GizmoTool::All:		operation = ImGuizmo::OPERATION::UNIVERSAL;	break;
			default: break;
			}

			switch (context->gizmoConstraint) {
			case GizmoConstraint::X:
				if (operation == ImGuizmo::OPERATION::TRANSLATE)	operation = ImGuizmo::OPERATION::TRANSLATE_X;
				else if (operation == ImGuizmo::OPERATION::ROTATE)	operation = ImGuizmo::OPERATION::ROTATE_X;
				else if (operation == ImGuizmo::OPERATION::SCALE)	operation = ImGuizmo::OPERATION::SCALE_X;
				break;
			case GizmoConstraint::Y:
				if (operation == ImGuizmo::OPERATION::TRANSLATE)	operation = ImGuizmo::OPERATION::TRANSLATE_Y;
				else if (operation == ImGuizmo::OPERATION::ROTATE)	operation = ImGuizmo::OPERATION::ROTATE_Y;
				else if (operation == ImGuizmo::OPERATION::SCALE)	operation = ImGuizmo::OPERATION::SCALE_Y;
				break;
			case GizmoConstraint::Z:
				if (operation == ImGuizmo::OPERATION::TRANSLATE)	operation = ImGuizmo::OPERATION::TRANSLATE_Z;
				else if (operation == ImGuizmo::OPERATION::ROTATE)	operation = ImGuizmo::OPERATION::ROTATE_Z;
				else if (operation == ImGuizmo::OPERATION::SCALE)	operation = ImGuizmo::OPERATION::SCALE_Z;
				break;
			default: break;
			}

			// determine the space the transform should be edited in
			ImGuizmo::MODE space = context->gizmoIsLocal ? ImGuizmo::LOCAL : ImGuizmo::WORLD;

			// draw the gizmo
			ImGuizmo::Manipulate(
				glm::value_ptr(camView),
				glm::value_ptr(camProj),
				operation,
				space,
				glm::value_ptr(transform), nullptr,
				snap_enabled ? snap_vals : nullptr
			);

			// update the transform
			context->usingGizmo = ImGuizmo::IsUsing();
			if (context->usingGizmo) {

				vec3 skew;
				vec4 perspective;

				// decompose tranform matrix.
				glm::decompose(
					transform,
					T.scale,
					T.orientation,
					T.position,
					skew,
					perspective
				);

				// normalize orientation and update euler cache.
				T.orientation = glm::normalize(T.orientation);
				T.eulerCache = glm::degrees(glm::eulerAngles(T.orientation));
			}
		}


		FrameBuffer* frameBuffer = Renderer::getFrameBuffer();


		// mouse select entity.
		if (context->focused == Panel::Viewport && Input::IsMouseJustPressed(MOUSE_BUTTON_LEFT) && !context->usingGizmo) {

			// compute the read location in the buffer.
			i32 readX = std::clamp(static_cast<i32>(mp.x - context->minBound.x), 0, viewportSize.x - 1);
			i32 readY = std::clamp(static_cast<i32>(context->maxBound.y - mp.y), 0, viewportSize.y - 1);

			// read pixel from entity ID buffer.
			u32 pixelVal;
			bindFrameBuffer(*frameBuffer);
			glReadBuffer(GL_COLOR_ATTACHMENT4);
			glReadPixels(readX, readY, 1, 1, GL_RED_INTEGER, GL_INT, &pixelVal);
			unbindFrameBuffer();

			// select entity if the 'pixelVal' is a valid entity ID, deselect otherwise.
			context->selectedEntity = (pixelVal == UINT32_MAX) ? Entity() : Entity((entt::entity)pixelVal, context->scene.get());
		}
	}

} // mk