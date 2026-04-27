#pragma once

#include "config.hpp"
#include "layer.hpp"

namespace MK {

	class ImGuiLayer : public Layer {
	public:
		ImGuiLayer();
		~ImGuiLayer();

		virtual void OnAttach() override;
		virtual void OnDetach() override;
		virtual void OnEvent(Event& e) override;
		virtual void OnUpdate(f32 dt) override;
		virtual void OnUIRender() override;

		void Begin();
		void End();

	private:
	};

} // MK