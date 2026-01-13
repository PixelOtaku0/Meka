#include <Game/Game.hpp>
#include <iostream>

#include <scene.hpp>
#include <Game/Components.hpp>

namespace MK {

	void GameLayer::OnAttach() {
		std::cout << "Game layer attached!\n";

		Entity a = scn.creatEntity();
		Entity b = scn.creatEntity();

		a.AddComponent<TransformComponent>(
			vec3(0.0f, 4.0f, 8.0f),
			vec3(0.0f, 0.0f, 0.0f),
			vec3(1.0f, 1.0f, 1.0f)
		);

		b.AddComponent<TransformComponent>(
			vec3(0.0f, 3.0f, 6.0f),
			vec3(0.0f, 0.0f, 0.0f),
			vec3(1.0f, 1.0f, 1.0f)
		);

	}
	void GameLayer::OnDetach() {
		std::cout << "Game layer detached!\n";
	}
	void GameLayer::OnUpdate(f32 dt) {
		std::cout << "Game layer updating ...\n";

		for (auto [entity, transform] : scn.get().view<TransformComponent>().each()) {
			std::cout << "Entity {" << (u32)entity << "} = " << "[" << transform.position.x << "," << transform.position.y << "," << transform.position.z << "]\n";
		}
	}

} // MK