#pragma once

#include <Meka/Meka.hpp>
#include "EditorCamera.hpp"

namespace MK {

	class Editor : public MK::Layer {
	public:
		Editor() = default;

		virtual void OnAttach() override;
		virtual void OnDetach() override;
		virtual void OnEvent(Event& e) override;
		virtual void OnUpdate(f32 dt) override;
		virtual void OnUIRender() override;

	private:
		FrameBuffer m_viewportFrameBuffer;

		AssetHandle m_model0 = {};
		AssetHandle m_shader0 = {};

		EditorCamController m_camController;

		Ref<Scene> m_scene = nullptr;
	};

} // MK