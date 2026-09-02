#include <Editor.hpp>
#include <Viewport.hpp>
#include <EditorCamera.hpp>
#include <ImGuizmo.h>
#include <systems/input.hpp>

namespace mk {

	static i32 currentTex = 9;

	Viewport::Viewport(EditorContext* context) : EditorPanel(context) {
		
	}

	void Viewport::draw(EditorCamController& camController) {

		ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0.0f, 0.0f));
		if (ImGui::Begin("Viewport")) {
			ImVec2 tabBarOffset = ImGui::GetCursorPos();

			FrameBuffer* frameBuffer = Renderer::getFrameBuffer();

			// update state.
			if (ImGui::IsWindowHovered()) m_context->focused = Panel::Viewport;

			// if the view port window size is not the same as the framebuffer size, resize frame buffer.
			auto windowSize = ImGui::GetContentRegionAvail();
			auto viewportSize = getSize();
			if ((viewportSize.x != windowSize.x || viewportSize.y != windowSize.y) && windowSize.x > 0.0f && windowSize.y > 0.0f) {
				camController.updateAspect(m_context->scene, (f32)windowSize.x / (f32)windowSize.y);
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
			m_minBound = { mb.x + tabBarOffset.x, mb.y + tabBarOffset.y };
			m_maxBound = { mb.x + ws.x, mb.y + ws.y };

			// draw gizmos
			if (m_context->selectedEntity && m_context->gizmoMode != Gizmo::None) {

				// ImGuizmo setup
				ImGuizmo::SetOrthographic(false);
				ImGuizmo::SetDrawlist();
				ImGuizmo::SetRect((f32)m_minBound.x, (f32)m_minBound.y, (f32)(m_maxBound.x - m_minBound.x), (f32)(m_maxBound.y - m_minBound.y));

				// camera matrices
				mat4 camProj = camController.getProj();
				mat4 camView = camController.getView();

				// transform component
				TransformComponent& T = m_context->selectedEntity.GetComponent<TransformComponent>();

				// transform matrix
				mat4 transform = glm::translate(mat4(1.0f), T.position) * glm::toMat4(T.orientation) * glm::scale(mat4(1.0f), T.scale);

				// Snapping
				f32 snap_val = (bool)(m_context->gizmoMode & (i8)ImGuizmo::OPERATION::ROTATE) ? 45.0f : 0.5f;
				f32 snap_vals[3] = { snap_val, snap_val, snap_val };

				// Draw Gizmo
				ImGuizmo::Manipulate(
					glm::value_ptr(camView),
					glm::value_ptr(camProj),
					(ImGuizmo::OPERATION)m_context->gizmoMode,
					m_context->gizmoIsLocal ? ImGuizmo::LOCAL : ImGuizmo::WORLD,
					glm::value_ptr(transform), nullptr,
					m_context->ctrl ? snap_vals : nullptr
				);

				// Update the entitie's transform.
				m_context->usingGizmo = ImGuizmo::IsUsing();
				if (m_context->usingGizmo) {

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
				m_context->gizmoMode = Gizmo::None;
			}

			// mouse select entity.
			if (m_context->focused == Panel::Viewport && Input::IsMouseJustPressed(MOUSE_BUTTON_LEFT) && !m_context->usingGizmo) {

				// compute the read location in the buffer.
				i32 readX = std::clamp(static_cast<i32>(mp.x - m_minBound.x), 0, viewportSize.x - 1);
				i32 readY = std::clamp(static_cast<i32>(m_maxBound.y - mp.y), 0, viewportSize.y - 1);

				// read pixel from entity ID buffer.
				u32 pixelVal;
				bindFrameBuffer(*frameBuffer);
				glReadBuffer(GL_COLOR_ATTACHMENT4);
				glReadPixels(readX, readY, 1, 1, GL_RED_INTEGER, GL_INT, &pixelVal);
				unbindFrameBuffer();

				// select entity if the 'pixelVal' is a valid entity ID, deselect otherwise.
				m_context->selectedEntity = (pixelVal == UINT32_MAX) ? Entity() : Entity((entt::entity)pixelVal, m_context->scene.get());
			}
		}
		ImGui::PopStyleVar();
		ImGui::End();
	}

	ivec2 Viewport::getSize() {
		return m_maxBound - m_minBound;
	}
	ivec2 Viewport::getMinBound() {
		return m_minBound;
	}
	ivec2 Viewport::getMaxBound() {
		return m_maxBound;
	}

} // mk