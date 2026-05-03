#pragma once

#include <Meka/Meka.hpp>
#include "EditorCamera.hpp"
#include "SceneHierarchyPanel.hpp"

namespace MK {

	class Editor : public MK::Layer {
	public:
		Editor();

		virtual void OnAttach() override;
		virtual void OnDetach() override;
		virtual void OnEvent(Event& e) override;
		virtual void OnUpdate(f32 dt) override;
		virtual void OnUIRender() override;

	private:
		FrameBuffer m_viewportFrameBuffer;
		ivec2 m_viewportSize = { 1, 1 };

		EditorCamController m_camController;
		Entity m_selectedEntity = {};
		Ref<Scene> m_scene = nullptr;

		SceneHierarchyPanel m_sceneHierarcgyPanel;
	};

} // MK