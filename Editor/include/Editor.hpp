#pragma once

#include <Meka/Meka.hpp>
#include "EditorCamera.hpp"
#include "SceneHierarchyPanel.hpp"
#include "PropertiesPanel.hpp"

namespace MK {

	enum class Panel : u8 {
		SceneHeirarchy,
		Properties,
		Viewport,
	};

	struct EditorContext {
		Panel focused = Panel::Viewport;
		Entity selectedEntity = {};
		Ref<Scene> scene = nullptr;
	};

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

		EditorContext m_context = {};
		SceneHierarchyPanel m_sceneHierarcgyPanel;
		PropertiesPanel m_propertiesPanel;
	};

} // MK