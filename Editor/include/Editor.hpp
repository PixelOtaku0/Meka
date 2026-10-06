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

	enum class GizmoTool: u8 {
		None,
		Translate,
		Rotate,
		Scale,
		All,
	};

	enum class GizmoConstraint: u8 {
		None,
		X,
		Y,
		Z,
	};

	struct EditorContext {

		// viewport stuff
		i32 focused							= -1;						// the index of the `focused` panel in the `EditorPanelManager`'s registry

		bool usingGizmo						= false;					// is a gizmo being used???
		bool gizmoIsLocal					= false;					// is the gizmo operating in local or world space???
		GizmoTool gizmoTool					= GizmoTool::None;			// the tool/gizmo being used (translate, rotate, or scale)
		GizmoConstraint gizmoConstraint		= GizmoConstraint::None;	// the constraint that's been added to the current tool/gizmo
		
		ivec2 minBound						= ivec2(1);					// the minimum bound of the window
		ivec2 maxBound						= ivec2(1);					// the maximum bound of the window
		EditorCamController* camController	= nullptr;					// a pointer to the editor camera controller


		// scene hierarchy stuff
		Entity selectedEntity = {};										// the selected entity. TODO: might turn this into a vector for multi-select
		Ref<Scene> scene = nullptr;										// the currently being edited scene. TODO: add the runtime scene as well
		AssetHandle selectedMaterial = {};								// the selected material for editing
		std::deque<Entity> entityDeleteQueue;							// entities to be deleted

		// content browser stuff
		path currentDir = "";											// the current open directory in the content browser panel

	};

	/*
	This is basically the ENTIRE application. This is the logic layer that is attached to the mk::Application which provides all the logic for the
	Editor
	*/
	class Editor : public mk::Layer {
	public:
		virtual void OnAttach() override;
		virtual void OnDetach() override;
		virtual void OnEvent(Event& e) override;
		virtual void OnUpdate(f32 dt) override;
		virtual void OnUIRender() override;

	private:
		EditorContext m_context = {};
		EditorCamController m_camController = {};
		EditorPanelManager m_editorPanelManager = {};
	};

} // mk