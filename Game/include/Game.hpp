#pragma once

#include <Meka/Meka.hpp>
#include <Terrain.hpp>
#include <CameraController.hpp>
#include <renderer.hpp>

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

		Renderer renderer;

		// Currently Selected Block
		BlockType selectedBlock = BlockType::DIRT;

		// Asset Handles
		AssetHandle font0 = {};
		AssetHandle shader0 = {};
		AssetHandle model0 = {};

		// UI
		bool TabOpen = false;
	};

} // MK