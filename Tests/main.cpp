#include <Meka/Meka.hpp>
#include "TestLayer.hpp"

#define __DEBUG__

i32 main() {

	MK::AppSpec spec = {};
	spec.Title = "UI-Test";
	spec.Width = 1280;
	spec.Height = 720;

	std::cout << "Init\n";
	MK::Application::Init(spec);

	// Load Texture.
	MK::TextureSettings settings = {};
	settings.MIN_FILTER = MK::TextureMinFilter::NEAREST;
	settings.MAG_FILTER = MK::TextureMagFilter::NEAREST;


	std::cout << "LoadTexture\n";
	MK::AssetManager::loadTexture("test",
		{ "assets/images/YT_icon.png" },
		settings
	);

	// Load font.
	MK::FontLoadConfig loadConfig = {};
	loadConfig.fontPath = "assets/fonts/JetBrainsMono-Regular.ttf";
	loadConfig.fontSize = 18;
	loadConfig.atlasSize = 256;


	std::cout << "LoadFont\n";
	MK::AssetManager::loadFont("font0", loadConfig);

	// Create Shader
	MK::ShaderCreateConfig cfg = {};
	cfg.vertSrc = R"(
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
	cfg.fragSrc = R"(
		#version 430 core

		layout (location = 0) in vec3 Norm;
		layout (location = 1) in vec2 UV;

		layout (location = 0) out vec4 fragCol;

		void main() {
			fragCol = vec4(abs(Norm), 1.0);
		}
	)";
	MK::AssetManager::makeShader("shader0", cfg);

	// Load model
	MK::AssetManager::loadModel("model0", { "assets/models/cube.glb" });


	MK::Application::pushLayer(MakeRef<MK::TestLayer>());
	MK::Application::Run();
	MK::Application::Shutdown();

	return 0;
}