#include <Editor.hpp>
#include <Viewport.hpp>
#include <EditorCamera.hpp>
#include <ImGuizmo.h>

namespace MK {

	Viewport::Viewport(EditorContext* context) : m_context(context) {

		// setup framebuffer
		FrameBufferCreateConfig frameBufferCreateConfig = {};
		frameBufferCreateConfig.width = 1;
		frameBufferCreateConfig.height = 1;
		frameBufferCreateConfig.depthAttachment = TextureFormat::D24S8;
		frameBufferCreateConfig.colorAttachments = { TextureFormat::RGBA, TextureFormat::R32UI };		// Color, EntityID

		m_frameBuffer.setData(frameBufferCreateConfig);
	}

	void Viewport::draw(EditorCamController& camController) {

		ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0.0f, 0.0f));
		if (ImGui::Begin("Viewport")) {
			ImVec2 tabBarOffset = ImGui::GetCursorPos();

			if (ImGui::IsWindowHovered()) m_context->focused = Panel::Viewport;

			// if the view port window size is not the same as the framebuffer size, resize frame buffer.
			auto windowSize = ImGui::GetContentRegionAvail();
			auto viewportSize = getSize();
			if ((viewportSize.x != windowSize.x || viewportSize.y != windowSize.y) && windowSize.x > 0.0f && windowSize.y > 0.0f) {
				m_frameBuffer.resize(windowSize.x, windowSize.y);
				camController.updateAspect(m_context->scene, (f32)windowSize.x / (f32)windowSize.y);
			}

			// draw framebuuffer image onto the viewport.
			ImGui::Image(
				m_frameBuffer.getColorAttachmentID(0),
				ImVec2(windowSize.x, windowSize.y),
				ImVec2(0, 1),
				ImVec2(1, 0)
			);

			auto mp = ImGui::GetMousePos();
			auto ws = ImGui::GetWindowSize();
			auto mb = ImGui::GetWindowPos();

			// set the viewport bounds.
			m_minBound = { mb.x + tabBarOffset.x, mb.y + tabBarOffset.y };
			m_maxBound = { mb.x + ws.x, mb.y + ws.y };

			// mouse select entity.
			if (m_context->focused == Panel::Viewport && Input::IsMouseJustPressed(MOUSE_BUTTON_LEFT)) {
				i32 readX = mp.x - m_minBound.x;
				i32 readY = m_maxBound.y - mp.y;

				u32 pixelVal;
				m_frameBuffer.bind();
				glReadBuffer(GL_COLOR_ATTACHMENT1);
				glReadPixels(readX, readY, 1, 1, GL_RED_INTEGER, GL_INT, &pixelVal);
				m_frameBuffer.unbind();

				// if the value is valid, select the entity with that ID.
				if (pixelVal != UINT32_MAX) m_context->selectedEntity = Entity((entt::entity)pixelVal, m_context->scene.get());
			}

			// draw gizmos
			if (m_context->selectedEntity && m_context->gizmoMode != Gizmo::None) {

				// ImGuizmo setup
				ImGuizmo::SetOrthographic(false);
				ImGuizmo::SetDrawlist();
				ImGuizmo::SetRect(ImGui::GetWindowPos().x, ImGui::GetWindowPos().y, (float)ImGui::GetWindowWidth(), (float)ImGui::GetWindowHeight());

				// Camera
				mat4 camProj = camController.getProj();
				mat4 camView = camController.getView();

				// Entity
				TransformComponent& T = m_context->selectedEntity.GetComponent<TransformComponent>();

				// transform.
				mat4 transform = glm::translate(mat4(1.0f), T.position) * glm::toMat4(T.orientation) * glm::scale(mat4(1.0f), T.scale);

				// Snapping
				bool snap_enabled = (Input::IsKeyPressed(KEY_LEFT_CTRL) || Input::IsKeyPressed(KEY_LEFT_CTRL));
				f32 snap_val = (bool)((i8)m_context->gizmoMode & (i8)ImGuizmo::OPERATION::ROTATE) ? 45.0f : 0.5f;
				f32 snap_vals[3] = { snap_val, snap_val, snap_val };

				mat4 deltaMatrix = mat4(1.0f);

				// Draw Gizmo
				ImGuizmo::Manipulate(
					glm::value_ptr(camView), glm::value_ptr(camProj),
					(ImGuizmo::OPERATION)m_context->gizmoMode, ImGuizmo::WORLD,
					glm::value_ptr(transform), glm::value_ptr(deltaMatrix),
					(snap_enabled ? snap_vals : nullptr)
				);

				// Update the entitie's transform.
				if (ImGuizmo::IsUsing()) {

					// literally held together by prayers ...it still doesn't really work tho
					vec3 skew;
					vec4 perspective;
					quat orientation;

					glm::decompose(
						transform,
						T.scale,
						orientation,
						T.position,
						skew,
						perspective
					);

					mat3 deltaRotMatrix(deltaMatrix);
					quat deltaRotQuat(deltaRotMatrix);
					T.orientation = glm::normalize(deltaRotQuat * T.orientation);
				}
			}
			else {
				m_context->gizmoMode = Gizmo::None;
			}
		}
		ImGui::PopStyleVar();
		ImGui::End();
	}

	void Viewport::bind() {
		m_frameBuffer.bind();
	}
	void Viewport::unbind() {
		m_frameBuffer.unbind();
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

} // MK