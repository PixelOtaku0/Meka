#include <Game.hpp>

// enable debug mode
#define __DEBUG__


int main() {

	// Application Specification.
	MK::AppSpec spec;
	spec.Width = 1280;
	spec.Height = 720;
	spec.Title = "Gun-Gala";
	spec.RootDir = "C:\\Dev\\Meka";

	// Init Application
	MK::Application::Init(spec);

	// Load Assets

	MK::TextureSettings settings = {};
	settings.MIN_FILTER = MK::TextureMinFilter::NEAREST;
	settings.MAG_FILTER = MK::TextureMagFilter::NEAREST;

	MK::AssetManager::loadTexture("terrain_diffuse",
		{ "assets/images/diffuse.png" },
		settings
	);

	MK::FontLoadConfig fontLoadConfig = {};
	fontLoadConfig.fontPath = "assets/fonts/whitrabt.ttf";
	fontLoadConfig.fontSize = 18;

	MK::AssetManager::loadFont("font0", fontLoadConfig);


	// ===> Shaders
	MK::ShaderCreateConfig scc0 = {};
	scc0.vertSrc = R"(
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
	)";
	scc0.fragSrc = R"(
		#version 430 core
	
		layout (location = 0) in vec3 normal;
		layout (location = 1) in vec2 uv;

		layout (location = 0) out vec4 fragCol;

		uniform sampler2D u_diffuse;

		void main() {
			fragCol = vec4(texture(u_diffuse, uv).rgb, 1.0);
		}
	)";
	MK::AssetManager::makeShader("phong shader", scc0);


	MK::ShaderCreateConfig scc1 = {};
	scc1.vertSrc = R"(
		#version 430 core

		layout (location = 0) in vec3 aPos;
		layout (location = 1) in vec3 aNorm;
		layout (location = 2) in vec2 aUV;

		layout (location = 0) out vec3 Norm;
		layout (location = 1) out vec2 UV;

		uniform mat4 MV;

		void main() {
			gl_Position = MV * vec4(aPos, 1.0);
			Norm = aNorm;
			UV = aUV;
		}
	)";
	scc1.fragSrc = R"(
		#version 430 core

		layout (location = 0) in vec3 Norm;
		layout (location = 1) in vec2 UV;

		layout (location = 0) out vec4 fragCol;

		void main() {
			fragCol = vec4(abs(Norm), 1.0);
		}
	)";
	MK::AssetManager::makeShader("shader0", scc1);


	// Load model
	MK::AssetManager::loadModel("model0", { "assets/models/cube.glb" });


	// Push Layers
	MK::Application::pushLayer(MakeRef<MK::GameLayer>());
	MK::Application::Run();
	MK::Application::Shutdown();

	return 0;
}