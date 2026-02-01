#pragma once

#include <config.hpp>
#include <layer.hpp>
#include <scene.hpp>
#include <objects.hpp>
#include <shader.hpp>
#include <camera.hpp>

#include <Game/Chunk.hpp>

namespace MK {

	class GameLayer: public Layer {
	public:
		GameLayer() = default;

		virtual void OnAttach() override;
		virtual void OnDetach() override;
		virtual void OnUpdate(f32 dt) override;

	private:
		Scene scn;

		Shader m_shader;
		Cam m_camera;

		std::unordered_map<u64, Chunk> m_chunks;
	};

} // MK