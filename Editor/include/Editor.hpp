#pragma once

#include <Meka/Meka.hpp>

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

		Ref<Scene> m_scene = nullptr;
	};

} // MK