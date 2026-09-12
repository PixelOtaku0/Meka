#pragma once

#include <Meka/Meka.hpp>
#include <EditorCamera.hpp>
#include <EditorPanel.hpp>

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

	enum class Tool {
		None,

		Translate,
		Rotate,
		Scale,

		Universal,
	};

	enum class Constraint {
		X,
		Y,
		Z,
	};

	struct EditorContext {
		
		bool alt = false;
		bool ctrl = false;
		bool shft = false;
		Panel focused = Panel::Viewport;

		bool usingGizmo = false;
		bool gizmoIsLocal = false;

		Gizmo gizmoMode = Gizmo::None;			// TODO: Split this into a "Tool + Constraint" system.
		
		// scene hierarchy stuff
		Entity selectedEntity = {};
		Ref<Scene> scene = nullptr;
		AssetHandle selectedMaterial = {};
		std::deque<Entity> 
		entityDeleteQueue;

		// viewport stuff
		ivec2 minBound = ivec2(1);
		ivec2 maxBound = ivec2(1);
		EditorCamController* camController = nullptr;

		// content browser stuff
		path currentDir = "";
	};

	class Editor : public mk::Layer {
	public:

		virtual void OnAttach() override;
		virtual void OnDetach() override;
		virtual void OnEvent(Event& e) override;
		virtual void OnUpdate(f32 dt) override;
		virtual void OnUIRender() override;

	private:

		// State
		EditorContext m_context = {};
		EditorCamController m_camController = {};
		EditorPanelManager m_editorPanelManager = {};

	};

} // mk