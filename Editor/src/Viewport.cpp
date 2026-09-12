#include <systems/input.hpp>
#include <Editor.hpp>
#include <Viewport.hpp>
#include <EditorCamera.hpp>

#include <imgui.h>
#include <ImGuizmo.h>

namespace mk {

	static i32 currentTex = 5;

	void ViewportDraw(struct EditorContext* context) {

		// ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0.0f, 0.0f));
		// if (ImGui::Begin("Viewport")) {
			ImVec2 tabBarOffset = ImGui::GetCursorPos();

			FrameBuffer* frameBuffer = Renderer::getFrameBuffer();

			// update state.
			if (ImGui::IsWindowHovered()) context->focused = Panel::Viewport;

			// if the view port window size is not the same as the framebuffer size, resize frame buffer.
			auto windowSize = ImGui::GetContentRegionAvail();
			auto viewportSize = context->maxBound - context->minBound;
			if ((viewportSize.x != windowSize.x || viewportSize.y != windowSize.y) && windowSize.x > 0.0f && windowSize.y > 0.0f) {
				context->camController->updateAspect(context->scene, (f32)windowSize.x / (f32)windowSize.y);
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

			// Switch between textures
			if (Input::IsKeyJustPressed(KEY_RIGHT)) currentTex = std::min((currentTex + 1), 9);
			if (Input::IsKeyJustPressed(KEY_LEFT)) 	currentTex = std::max((currentTex - 1), 0);
			if (Input::IsKeyJustPressed(KEY_SPACE)) println("Current Texture: {}{}{}", LGREEN, currentTex, RESET);

			// draw framebuuffer image onto the viewport.
			ImGui::Image(
				texIDs[currentTex],
				ImVec2(windowSize.x, windowSize.y),
				ImVec2(0, 1),
				ImVec2(1, 0)
			);

			auto mp = ImGui::GetMousePos();		// imgui mouse position, relative to the monitor's topleft
			auto ws = ImGui::GetWindowSize();	// imgui window (viewport) size
			auto mb = ImGui::GetWindowPos();	// imgui window position, relative to the monitor's topleft

			// set the viewport bounds.
			context->minBound = { mb.x + tabBarOffset.x, mb.y + tabBarOffset.y };
			context->maxBound = { mb.x + ws.x, mb.y + ws.y };

			// draw gizmos
			if (context->selectedEntity && context->gizmoMode != Gizmo::None) {

				// ImGuizmo setup
				ImGuizmo::SetOrthographic(false);
				ImGuizmo::SetDrawlist();
				ImGuizmo::SetRect((f32)context->minBound.x, (f32)context->minBound.y, (f32)(context->maxBound.x - context->minBound.x), (f32)(context->maxBound.y - context->minBound.y));

				// camera matrices
				mat4 camProj = context->camController->getProj();
				mat4 camView = context->camController->getView();

				// transform component
				TransformComponent& T = context->selectedEntity.GetComponent<TransformComponent>();

				// transform matrix
				mat4 transform = glm::translate(mat4(1.0f), T.position) * glm::toMat4(T.orientation) * glm::scale(mat4(1.0f), T.scale);

				// Snapping
				f32 snap_val = (bool)(context->gizmoMode & (i8)ImGuizmo::OPERATION::ROTATE) ? 45.0f : 0.5f;
				f32 snap_vals[3] = { snap_val, snap_val, snap_val };

				// Draw Gizmo
				ImGuizmo::Manipulate(
					glm::value_ptr(camView),
					glm::value_ptr(camProj),
					(ImGuizmo::OPERATION)context->gizmoMode,
					context->gizmoIsLocal ? ImGuizmo::LOCAL : ImGuizmo::WORLD,
					glm::value_ptr(transform), nullptr,
					context->ctrl ? snap_vals : nullptr
				);

				// Update the entitie's transform.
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
			else {
				context->gizmoMode = Gizmo::None;
			}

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
		// }
		// ImGui::PopStyleVar();
		// ImGui::End();
	}

} // mk