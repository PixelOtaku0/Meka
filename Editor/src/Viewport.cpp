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
		frameBufferCreateConfig.colorAttachments = { TextureFormat::RGBA };

		m_frameBuffer.setData(frameBufferCreateConfig);
	}

	void Viewport::draw(EditorCamController& camController) {

		ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0.0f, 0.0f));
		if (ImGui::Begin("Viewport")) {

			if (ImGui::IsWindowHovered()) m_context->focused = Panel::Viewport;

			// if the view port window size is not the same as the framebuffer size, resize frame buffer.
			ImVec2 windowSize = ImGui::GetContentRegionAvail();
			if ((m_size.x != windowSize.x || m_size.y != windowSize.y) && windowSize.x > 0.0f && windowSize.y > 0.0f) {

				m_size.x = windowSize.x;
				m_size.y = windowSize.y;

				m_frameBuffer.resize(m_size.x, m_size.y);
				camController.updateAspect(m_context->scene, (f32)m_size.x / (f32)m_size.y);
			}

			// draw framebuuffer image onto the viewport.
			ImGui::Image(
				m_frameBuffer.getColorAttachmentID(0),
				ImVec2(m_size.x, m_size.y),
				ImVec2(0, 1),
				ImVec2(1, 0)
			);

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
				T.rotation *= (180.0f / 3.1415926536f);	// Radians to Degrees

				mat4 transform = {};
				ImGuizmo::RecomposeMatrixFromComponents(
					glm::value_ptr(T.position),
					glm::value_ptr(T.rotation),
					glm::value_ptr(T.scale),
					glm::value_ptr(transform)
				);

				// Snapping
				bool snap_enabled = (Input::IsKeyPressed(KEY_LEFT_CTRL) || Input::IsKeyPressed(KEY_LEFT_CTRL));
				f32 snap_val = (bool)((i8)m_context->gizmoMode & (i8)ImGuizmo::OPERATION::ROTATE) ? 45.0f : 0.5f;
				f32 snap_vals[3] = { snap_val, snap_val, snap_val };

				// Draw Gizmo
				ImGuizmo::Manipulate(
					glm::value_ptr(camView), glm::value_ptr(camProj),
					(ImGuizmo::OPERATION)m_context->gizmoMode, ImGuizmo::LOCAL,
					glm::value_ptr(transform), nullptr,
					(snap_enabled ? snap_vals : nullptr)
				);

				// Update the entitie's transform.
				if (ImGuizmo::IsUsing()) {
					ImGuizmo::DecomposeMatrixToComponents(
						glm::value_ptr(transform),
						glm::value_ptr(T.position),
						glm::value_ptr(T.rotation),
						glm::value_ptr(T.scale)
					);

					T.rotation *= (180.0f / 3.1415926536f);	// Degrees to Radians
				}
				// if (ImGuizmo::IsUsing()) DecomposeMat4(transform.position, transform.rotation, transform.scale, transformMat4);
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
		return m_size;
	}

} // MK