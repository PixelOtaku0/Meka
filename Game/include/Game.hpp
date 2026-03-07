#pragma once

#include <Meka/Meka.hpp>
#include <Terrain.hpp>
#include <CameraController.hpp>

namespace MK {

	class GameLayer: public Layer {
	public:
		GameLayer() = default;

		virtual void OnAttach() override;
		virtual void OnDetach() override;
		virtual void OnUpdate(f32 dt) override;
		virtual void OnUIRender(UI::UIContext& ui) override;

	private:
		Ref<Scene> scene;
		CamController camController;
		Terrain terrain;
	};

} // MK