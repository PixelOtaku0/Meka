#pragma once

#include <Meka/Meka.hpp>
#include <EditorCamera.hpp>
#include <SceneHierarchyPanel.hpp>
#include <PropertiesPanel.hpp>
#include <Viewport.hpp>
#include <ContentBrowserPanel.hpp>
#include <MaterialEditPanel.hpp>

namespace mk {

	enum class Panel : u8 {
		SceneHeirarchy,
		Properties,
		Viewport,
		ContentBrowser,
		MaterialEdit
	};

	enum Gizmo : u32 {
		None = 0,

		TranslateX = (1u << 0),
		TranslateY = (1u << 1),
		TranslateZ = (1u << 2),
		Translate = TranslateX | TranslateY | TranslateZ,

		RotateX = (1u << 3),
		RotateY = (1u << 4),
		RotateZ = (1u << 5),
		RotateScreen = (1u << 6),
		Rotate = RotateX | RotateY | RotateZ | RotateScreen,

		ScaleX = (1u << 7),
		ScaleY = (1u << 8),
		ScaleZ = (1u << 9),
		Scale = ScaleX | ScaleY | ScaleZ,

		ScaleXU = (1u << 11),
		ScaleYU = (1u << 12),
		ScaleZU = (1u << 13),
		ScaleU = ScaleXU | ScaleYU | ScaleZU,

		Bounds = (1u << 10),
		Universal = Translate | Rotate | ScaleU,
	};

	struct EditorContext {
		
		bool alt = false;
		bool ctrl = false;
		bool shft = false;

		bool usingGizmo = false;
		bool gizmoIsLocal = false;

		Panel focused = Panel::Viewport;
		Gizmo gizmoMode = Gizmo::None;			// TODO: Split this into a "Tool + Constraint" system.

		AssetHandle selectedMaterial = {};

		Entity selectedEntity = {};
		Ref<Scene> scene = nullptr;
	};

	class Editor : public mk::Layer {
	public:
		Editor();

		virtual void OnAttach() override;
		virtual void OnDetach() override;
		virtual void OnEvent(Event& e) override;
		virtual void OnUpdate(f32 dt) override;
		virtual void OnUIRender() override;

	private:

		// State
		EditorContext m_context = {};
		EditorCamController m_camController = {};

		// Panels
		SceneHierarchyPanel m_sceneHierarcgyPanel;
		PropertiesPanel m_propertiesPanel;
		Viewport m_viewport;
		ContentBrowserPanel m_contentBrowserPanel;
		MaterialEditPanel m_matEditPanel;
	};

} // mk