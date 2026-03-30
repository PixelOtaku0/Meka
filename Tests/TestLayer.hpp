#pragma once

#include <Meka/Meka.hpp>
#include <reactphysics3d/reactphysics3d.h>

namespace MK {

	class TestLayer : public MK::Layer {
	public:
		TestLayer() = default;

		virtual void OnAttach() override;
		virtual void OnDetach() override;
		virtual void OnUpdate(f32 dt) override;
		virtual void OnUIRender(UI::UIContext& ui) override;

		AssetHandle font0 = {};
		AssetHandle model0 = {};
	};

} // ui