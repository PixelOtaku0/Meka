#pragma once

#include <Meka/Meka.hpp>

namespace MK {

	class ModelViewerLayer : public MK::Layer {
	public:
		ModelViewerLayer() = default;

		virtual void OnAttach() override;
		virtual void OnDetach() override;
		virtual void OnEvent(Event& e) override;
		virtual void OnUpdate(f32 dt) override;
		virtual void OnUIRender(UI::UIContext& ui) override;

	private:

		std::vector<f32> verts;
		std::vector<u32> indices;

		VertexArray vao;
		VertexBuffer vbo;
		IndexBuffer ibo;
		
		AssetHandle shader0 = {};
	};

} // MK