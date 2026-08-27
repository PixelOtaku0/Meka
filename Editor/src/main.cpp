#include <Meka/Meka.hpp>
#include <Editor.hpp>

static f32 yaw = 0.0f;
static f32 pitch = 0.0f;
static vec3 forward = vec3(1.0f, 0.0f, 0.0f);
static vec3 up = vec3(0.0f, 1.0f, 0.0f);

class Test : public mk::Layer {
public:

	virtual void OnAttach() {

		// Create Scene
		scene = mk::MakeRef<mk::Scene>();

		// Create Entities
		{
			light = scene->creatEntity();
			auto& tagComponent = light.GetComponent<mk::TagComponent>();
			auto& transformComponent = light.GetComponent<mk::TransformComponent>();
			auto& lightComponent = light.AddComponent<mk::LightComponent>();

			tagComponent.tag = "Light";
			
			transformComponent.position = vec3(-2.0f, 2.0f, 0.0f);
			transformComponent.orientation = quat(1.0f, 0.0f, 0.0f, 0.0f);
			transformComponent.scale = vec3(1.0f, 1.0f, 1.0f);

			lightComponent.type = 1;
			lightComponent.enabled = true;
			lightComponent.range = 4.0f;
			lightComponent.intensity = 0.8f;
			lightComponent.color = vec3(1.0f, 1.0f, 1.0f);
		}
		{
			model = scene->creatEntity();
			auto& tagComponent = model.GetComponent<mk::TagComponent>();
			auto& transformComponent = model.GetComponent<mk::TransformComponent>();
			auto& modelComponent = model.AddComponent<mk::ModelComponent>();

			tagComponent.tag = "Model";

			modelComponent.handle = mk::AssetManager::loadModel("Project/models/ball.glb", {});
			
			transformComponent.position = vec3(0.0f, 0.0f, 0.0f);
			transformComponent.orientation = quat(1.0f, 0.0f, 0.0f, 0.0f);
			transformComponent.scale = vec3(1.0f, 1.0f, 1.0f);
		}
		{
			cam = scene->creatEntity();
			auto& tagComponent = cam.GetComponent<mk::TagComponent>();
			auto& transformComponent = cam.GetComponent<mk::TransformComponent>();
			auto& camComponent = cam.AddComponent<mk::CameraComponent>();

			tagComponent.tag = "Camera";
			
			camComponent.asp = 800.0f / 600.0f;
			camComponent.fov = glm::radians(60.0f);
			camComponent.near_clip = 0.1f;
			camComponent.far_clip = 1000.0f;
			camComponent.delta = true;
			
			transformComponent.position = vec3(-8.0f, 0.0f, 0.0f);
			transformComponent.orientation = quat(1.0f, 0.0f, 0.0f, 0.0f);
			transformComponent.scale = vec3(1.0f, 1.0f, 1.0f);
		}

		mk::Renderer::getFrameBuffer()->resize(800, 600);
	};
	virtual void OnDetach() {

	};
	virtual void OnEvent(mk::Event& e) {
		mk::EventDispatcher d(e);

		d.dispatch<mk::WindowCloseEvent>([](mk::WindowCloseEvent& e) -> bool {
			mk::Application::Terminate();
			return false;
		});

		d.dispatch<mk::WindowResizeEvent>([](mk::WindowResizeEvent& e) -> bool {
			mk::println("[WindowResizeEvent] New Size: [{}, {}]", e.width, e.height);
			mk::Renderer::getFrameBuffer()->resize(e.width, e.height);
			return false;
		});

	};
	virtual void OnUpdate(f32 dt) {

		// Clear default frame buffer attachments.
		glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT);

		// Update camera
		auto& camComponent = cam.GetComponent<mk::CameraComponent>();
		auto& transformComponent = cam.GetComponent<mk::TransformComponent>();

		f32 twoPI = glm::radians(360.0f);
		f32 dTheta = glm::radians(30.0f) * dt;
		
		if (mk::Input::IsKeyPressed(mk::KEY_LEFT)) yaw = ((yaw + dTheta) >= twoPI) ? (yaw + dTheta) - twoPI : (yaw + dTheta);
		if (mk::Input::IsKeyPressed(mk::KEY_RIGHT)) yaw = ((yaw - dTheta) <= 0) ? (yaw - dTheta) + twoPI : (yaw - dTheta);
		if (mk::Input::IsKeyPressed(mk::KEY_UP)) pitch = std::clamp(((pitch + dTheta) >= twoPI) ? (pitch + dTheta) - twoPI : (pitch + dTheta), glm::radians(-89.0f), glm::radians(89.0f));
		if (mk::Input::IsKeyPressed(mk::KEY_DOWN)) pitch = std::clamp(((pitch - dTheta) <= 0) ? (pitch - dTheta) + twoPI : (pitch - dTheta), glm::radians(-89.0f), glm::radians(89.0f));

		forward = glm::normalize(vec3(cos(pitch) * cos(yaw), sin(pitch), cos(pitch) * sin(yaw)));

		// Begin rendering
		mk::FrameData frameData = {};
		frameData.eye = transformComponent.position;
		frameData.proj = camComponent.GetProj();
		frameData.view = glm::lookAt(transformComponent.position, transformComponent.position + forward, up);
		frameData.minBound = vec2(0.0f, 0.0f);
		frameData.maxBound = vec2(800.0f, 600.0f);

		mk::Renderer::begin(frameData);
		mk::Renderer::submitLight(light);
		mk::Renderer::submitModel(model, true);
		mk::Renderer::end();

	};
	virtual void OnUIRender() {
		
		if (ImGui::Begin("Viewport")) {

			ImGui::Text("Yaw: %f, Pitch: %f", glm::degrees(yaw), glm::degrees(pitch));
			ImGui::Text("Forward: [%f, %f, %f]", forward.x, forward.y, forward.z);
			ImGui::Separator();

			ImGui::Image(
				mk::Renderer::getFrameBuffer()->getColorAttachmentID(0),
				ImVec2(400, 300),
				ImVec2(0, 1),
				ImVec2(1, 0)
			);

		}
		ImGui::End();
	};

private:
	mk::Ref<mk::Scene> scene;
	mk::Entity light = {};
	mk::Entity model = {};
	mk::Entity cam = {};
};





i32 main(i32 argc, char** argv) {

	// Check if the user entered the project path, and check if the project path is also a valid 'Meka' project.
	ASSERT((argc >= 2), "Expected project path!!!");
	ASSERT((std::filesystem::exists(path(argv[1]) / ".meka")), "Expected the first arguement to be a valid project path. Try ./executable.exe <path to project>");

	mk::AppSpec spec = {};
	spec.Title = "Editor";
	spec.Width = 1280;
	spec.Height = 768;
	spec.ProjectPath = path(argv[1]).lexically_normal();

	// Init, Run, and Shutdown Application
	mk::Application::Init(spec);

	mk::Application::pushLayer(mk::MakeRef<mk::Editor>());
	mk::Application::Run();
	mk::Application::Shutdown();

	return 0;
}