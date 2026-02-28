#pragma once

#include <Meka/Meka.hpp>

namespace MK {

	class TestLayer : public MK::Layer {
	public:
		TestLayer() = default;

		virtual void OnAttach() override;
		virtual void OnDetach() override;
		virtual void OnUpdate(f32 dt) override;
		virtual void OnUIRender(UI::UIContext& ui) override;

	private:
		UI::UIRenderer m_renderer;
	};

} // ui