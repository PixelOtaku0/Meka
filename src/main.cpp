#include <iostream>
#include <application.hpp>

#include <Game/Game.hpp>


int main() {

	// Application Specification.
	MK::AppSpec spec;
	spec.Width = 1280;
	spec.Height = 720;
	spec.Title = "MineKraft";

	// Init Application
	MK::Application::Init(spec);

	// Load Assets
	MK::AssetManager::loadTexture("terrain_diffuse", "C:/Users/ncube/Other_projects/MineKraft/assets/images/diffuse.png");

	// Make Shaders
	MK::AssetManager::makeShader(
		"phong shader",

		R"(
			#version 430 core

			layout (location = 0) in vec3 aPos;
			layout (location = 1) in vec3 aNorm;
			layout (location = 2) in vec2 aUV;

			layout (location = 0) out vec3 normal;
			layout (location = 1) out vec2 uv;

			uniform	mat4 u_VP;
			uniform	mat4 u_M;

			void main() {
				gl_Position = u_VP * u_M * vec4(aPos, 1.0);
				normal = aNorm;
				uv = aUV;
			}
		)",

		R"(
			#version 430 core
				
			layout (location = 0) in vec3 normal;
			layout (location = 1) in vec2 uv;

			layout (location = 0) out vec4 fragCol;

			uniform sampler2D u_diffuse;

			void main() {
				fragCol = vec4(texture(u_diffuse, uv).rgb, 1.0);
			}
		)"
	);
	MK::AssetManager::makeShader(
		"quad shader",

		R"(
			#version 430 core

			layout (location = 0) in vec3 aPos;

			void main() {
				gl_Position = vec4(aPos, 1.0);
			}
		)",

		R"(
			#version 430 core

			layout (location = 0) out vec4 fragCol;
			uniform vec3 u_Col;

			void main() {
				fragCol = vec4(u_Col, 1.0);
			}
		)"
	);


	// Push Layers
	MK::Application::pushLayer(
		MakeRef<MK::GameLayer>()
	);

	MK::Application::Run();
	MK::Application::Shutdown();

	return 0;
}