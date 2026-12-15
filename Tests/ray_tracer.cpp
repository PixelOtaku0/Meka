#include <Meka/Meka.hpp>
#include <Meka/extern/ImGui/include/imgui.h>

constexpr u64 CHANNELS = 4;		// I'm using a texture with 4 channels i.e. Red, Green, Blue, Alpha


// The camera controller
class CameraController {
public:
	CameraController();

	void update(f32 dt);									// Update the camera controller.
	
	vec3 getPos() const;
	vec3 getForward() const;
	vec3 getRight() const;
	vec3 getUp() const;
	mat4 getProj() const;
	mat4 getView() const;

	void setAspect(f32 newAsp);
	void setPivot(vec3 newPos);

private:
	void updateDirVectors();
	void orbit(f32 dt);
	void pan(f32 dt);
	void fly(f32 dt);

private:
	bool delta			= false;							// have any of the camera properties changed?

	f32 asp				= 1.0f;								// the aspect ratio of the camera (width / height)
	f32 fov				= 60.0f;							// the field of view (in degrees)
	f32 near_clip		= 0.1f;								// the near clipping plane
	f32 far_clip		= 100.0f;							// the far clipping plane

	vec3 position		= vec3(0.0f);						// the camera's position
	quat orientation	= quat(1.0f, 0.0f, 0.0f, 0.0f);		// the camera's orientation

	mat4 proj			= mat4(1.0f);						// projection matrix
	mat4 view			= mat4(1.0f);						// view matrix

	f32 speed			= 10.0f;							// how fast the camera moves in 'fly' mode.
	f32 distance		= 8.0f;								// the distance from the pivot, used in 'orbit' mode.
	vec3 pivotPos		= { 0.0f, 0.0f, 0.0f };				// the pivot the camera orbits around, used in 'orbit' mode.
	vec3 pivotRot		= { 0.0f, 0.0f, 0.0f };				// the direction from the pivot the camera is in, used in 'orbit' mode.
	
	vec3 forward		= { 0.0f,  0.0f, -1.0f };			// The forward direction of the camera
	vec3 right			= { 1.0f,  0.0f,  0.0f };			// The right direction of the camera
	vec3 up				= { 0.0f,  1.0f,  0.0f };			// The up vector of the camera (just gonna be the world up vector, roll might not be implemented).

	f32 sensitivity		= 0.005f;							// the camera's sensititvity
	f32	panSpeedScale	= 0.002f;							// the speed at which panning happens, used in 'pan' mode
	
};



// basically a line that starts from a point in space (the origin) and extends infinitely in a particular direction (the direction)
struct Ray {
	vec3 origin = { 0.0f, 0.0f, 0.0f };
	vec3 direction = { 0.0f, 0.0f, 0.0f };

	Ray() = default;
};

// a triangle is defined by three vertices in 3D space. Each vertex is represented by a 3D vector (vec3) that specifies its position in space.
struct Triangle {
	vec3 v0 = { 0.0f, 0.0f, 0.0f };
	vec3 v1 = { 0.0f, 0.0f, 0.0f };
	vec3 v2 = { 0.0f, 0.0f, 0.0f };

	Triangle() = default;
};



// The Ray Tracer Logic Layer
class RayTracer : public mk::Layer {
public:
	RayTracer() = default;

	// Layer overrides
	virtual void OnAttach() override;
	virtual void OnEvent(mk::Event& e) override;
	virtual void OnUpdate(f32 dt) override;
	virtual void OnUIRender() override;

    void drawViewport();		// Draws the 'Viewport' window
    void drawControls();		// Draws the 'Controls' window
	
	vec3 shadePixel(vec2 uv);	// Computes the color of a pixel a particular ray passes through

private:

    b8 viewportUpdated	= false;		// has the viewport size been updated???
    ivec2 maxBound		= { 1, 1 };
    ivec2 minBound		= { 1, 1 };
	ivec2 windowSize	= { 0, 0 };
	
	mk::TextureSettings settings		= {};
	mk::TextureCreateConfig config		= {};
	mk::Ref<mk::Texture> outputTexture	= {};
	std::vector<u8> pixels				= {};

};


//========================================//
//             IMPLEMENTATION             //
//========================================//


// Entry point
i32 main(i32 argc, char** argv) {

	path projectPath = "Project/.meka";

	// Init, Run, and Shutdown Application
	mk::Application::Init(projectPath);
	mk::Application::pushLayer(mk::MakeRef<RayTracer>());
	mk::Application::Run();
	mk::Application::Shutdown();

	return 0;
}



// Camera controller

CameraController::CameraController() {

	// initialize the editor camera with default settings
	delta		= true;
	asp			= 1.0f;
	fov			= glm::radians(60.0f);
	near_clip	= 0.1f;
	far_clip	= 1000.0f;

	position	= vec3(-8.0f, 0.0f, 0.0f);
	orientation = quat(1.0f, 0.0f, 0.0f, 0.0f);

}

void CameraController::update(f32 dt) {
	
	// handle inputs & mode selection
	ivec2 mouseDelta	= mk::Input::GetMouseDelta();
	vec2 scrollDelta	= mk::Input::GetMouseScroll();
	bool isRMB			= mk::Input::IsMousePressed(mk::MOUSE_BUTTON_RIGHT);
	bool isMMB			= mk::Input::IsMousePressed(mk::MOUSE_BUTTON_MIDDLE);
	bool isShift		= mk::Input::IsKeyPressed(mk::KEY_LEFT_SHIFT) || mk::Input::IsKeyPressed(mk::KEY_RIGHT_SHIFT);
	bool isAlt			= mk::Input::IsKeyPressed(mk::KEY_LEFT_ALT) || mk::Input::IsKeyPressed(mk::KEY_RIGHT_ALT);
	bool flying			= false;

	// Determine operation mode dynamically based on mouse/trackpad modifiers
	if (isRMB && !isShift && !isAlt) {
		
		flying = true;
		isShift = isRMB;
		mk::Input::SetMouseMode(isShift ? mk::MouseMode::CAPTURED : mk::MouseMode::NORMAL);
		fly(dt);
	} 
	else if (isMMB || (isRMB && isShift)) {
		
		isShift = true;
		mk::Input::SetMouseMode(mk::MouseMode::CAPTURED);
		pan(dt);
	} 
	else if (isAlt || isRMB) {
		
		isShift = true;
		mk::Input::SetMouseMode(mk::MouseMode::CAPTURED);
		orbit(dt);
	} 
	else {
		isShift = false;
		mk::Input::SetMouseMode(mk::MouseMode::NORMAL);
	}

	// handle zoom
	if (scrollDelta.y != 0.0f) {
		
		float zoomFactor = scrollDelta.y * 0.1f * distance;
		distance = std::max(0.1f, distance - zoomFactor);
		
		// Adjust position relative to pivot
		if (flying) position = pivotPos - forward * distance;
	}

	// update basis vectors & matrices
	updateDirVectors();
	if (delta) proj = glm::perspective(fov, asp, near_clip, far_clip);
	view = glm::lookAt(position, position + forward, up);

}

vec3 CameraController::getPos() const {
	return position;
}
vec3 CameraController::getForward() const {
	return forward;
}
vec3 CameraController::getRight() const {
	return right;
}
vec3 CameraController::getUp() const {
	return up;
}
mat4 CameraController::getProj() const {
	return proj;
}
mat4 CameraController::getView() const {
	return view;
}

void CameraController::setAspect(f32 newAsp) {
	asp = newAsp;
	delta = true;
}
void CameraController::setPivot(vec3 newPos) {
	position = newPos;
}

void CameraController::updateDirVectors() {
		
	// Calculate forward vector from spherical angles (m_pivotRot.x = pitch, m_pivotRot.y = yaw)
	vec3 dir;
	dir.x = cos(pivotRot.y) * cos(pivotRot.x);
	dir.y = sin(pivotRot.x);
	dir.z = sin(pivotRot.y) * cos(pivotRot.x);

	forward = glm::normalize(dir);
	right   = glm::normalize(glm::cross(forward, vec3(0.0f, 1.0f, 0.0f)));
	up      = glm::normalize(glm::cross(right, forward));

	// Keep activeTransform orientation synced for external queries
	orientation = glm::quatLookAt(forward, up);

}
void CameraController::orbit(f32 dt) {
	
	ivec2 mdelta = mk::Input::GetMouseDelta();

	// Update the pitch and yaw
	pivotRot.y += mdelta.x * sensitivity;
	pivotRot.x -= mdelta.y * sensitivity;
	pivotRot.x = std::clamp(pivotRot.x, glm::radians(-89.0f), glm::radians(89.0f));

	// Update the forward, up, and right vectors
	updateDirVectors();

	// Position camera relative to orbit pivot
	position = pivotPos - forward * distance;

}
void CameraController::pan(f32 dt) {
	ivec2 mdelta = mk::Input::GetMouseDelta();

	float panSpeed = panSpeedScale * distance;
	vec3 deltaPos = (-right * (float)mdelta.x + up * (float)mdelta.y) * panSpeed;
	
	// shift both pivot and camera position in lockstep
	pivotPos += deltaPos;
	position += deltaPos;
	
}
void CameraController::fly(f32 dt) {
	ivec2 mdelta = mk::Input::GetMouseDelta();

	constexpr f32 sensitivity = 0.003f;

	// rotation (FPS style)
	if (mdelta.x != 0 || mdelta.y != 0) {
		pivotRot.y += mdelta.x * sensitivity;
		pivotRot.x -= mdelta.y * sensitivity;
		pivotRot.x = std::clamp(pivotRot.x, glm::radians(-89.0f), glm::radians(89.0f));
		
		updateDirVectors();
	}

	// movement (WASDQE)
	vec3 moveDir(0.0f);

	if (mk::Input::IsKeyPressed(mk::KEY_W)) moveDir += forward;
	if (mk::Input::IsKeyPressed(mk::KEY_S)) moveDir -= forward;
	if (mk::Input::IsKeyPressed(mk::KEY_D)) moveDir += right;
	if (mk::Input::IsKeyPressed(mk::KEY_A)) moveDir -= right;
	if (mk::Input::IsKeyPressed(mk::KEY_E)) moveDir += vec3(0.0f, 1.0f, 0.0f);
	if (mk::Input::IsKeyPressed(mk::KEY_Q)) moveDir -= vec3(0.0f, 1.0f, 0.0f);

	if (glm::length(moveDir) > 0.0f) {
		moveDir = glm::normalize(moveDir);
		position += moveDir * speed * dt;
		
		// Keep pivot ahead of camera so switching back to Orbit feels seamless
		pivotPos = position + forward * distance;
	}
}



// Ray Tracer

void RayTracer::OnAttach() {

		// create the texture
		settings.MAG_FILTER = mk::TextureMagFilter::NEAREST;
		settings.MIN_FILTER = mk::TextureMinFilter::NEAREST;
		
		config.Width = 1;
		config.Height = 1;
		config.Format = mk::TextureFormat::RGBA;

		outputTexture = mk::Texture::Create(config, settings);

		// initialize the buffer
		pixels.resize(config.Width * config.Height * CHANNELS, 255u);

		// set the default data
		outputTexture->SetPixelData(pixels);

}
void RayTracer::OnEvent(mk::Event& e) {
	mk::EventDispatcher d = { e };

	// close the application if the window close button is pressed
	d.dispatch<mk::WindowCloseEvent>(
		[](mk::WindowCloseEvent& e) -> bool {
			mk::Application::Terminate();
			return false;
		}
	);
}
void RayTracer::OnUpdate(f32 dt) {

    // clear the default frame buffer
	glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
	glClear(GL_COLOR_BUFFER_BIT);

    // resize buffers if necessary
    if (viewportUpdated) {
        
        // resize the texture
		MK_ASSERT((outputTexture.use_count() == 1u), "Ray Tracer", "Cannot delete texture, it has a ref count greater than 1");
		outputTexture = mk::Texture::Create(config, settings);		// re-assigning a texture here will first delete the old one and create a new one

        // resize the pixel buffer
        pixels.clear();
		pixels.resize(config.Width * config.Height * CHANNELS, 255u);
        
    }
		
    // iterate over every pixel and shade it
	ivec2 textureSize = outputTexture->getSize();

    for (u64 y = 0; y < textureSize.y; y++) {
        for (u64 x = 0; x < textureSize.x; x++) {
            u64 index = (y * textureSize.x + x) * CHANNELS;				// this is the index into the RED channel of a pixel.

			// get the color of this pixel
			vec2 uv = (vec2(x, y) / vec2(textureSize)) * 2.0f - 1.0f;
			vec3 color = glm::clamp(shadePixel(uv), vec3(0.0f), vec3(1.0f));

			// update the buffer
            pixels[index + 0] = static_cast<u8>(color.r * 255.0);		// RED
            pixels[index + 1] = static_cast<u8>(color.g * 255.0);		// GREEN
            pixels[index + 2] = static_cast<u8>(color.b * 255.0);		// BLUE
            pixels[index + 3] = 255u;									// ALPHA
        }
    }

	// update the texture
	outputTexture->SetPixelData(pixels);
}
void RayTracer::OnUIRender() {

	const ImGuiViewport* viewport = ImGui::GetMainViewport();
	ImGui::SetNextWindowPos(viewport->WorkPos);
	ImGui::SetNextWindowSize(viewport->WorkSize);
	ImGui::SetNextWindowViewport(viewport->ID);

	ImGuiWindowFlags window_flags = 0;
	window_flags |= ImGuiWindowFlags_MenuBar;
	window_flags |= ImGuiWindowFlags_NoDocking;
	window_flags |= ImGuiWindowFlags_NoTitleBar;
	window_flags |= ImGuiWindowFlags_NoCollapse;
	window_flags |= ImGuiWindowFlags_NoResize;
	window_flags |= ImGuiWindowFlags_NoMove;
	window_flags |= ImGuiWindowFlags_NoBringToFrontOnFocus;
	window_flags |= ImGuiWindowFlags_NoNavFocus;

	ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 0.0f);
	ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.0f);
	if (ImGui::Begin("FullScreenWindow", (bool*)0, window_flags)) {

		// Submit the DockSpace
		ImGuiIO& io = ImGui::GetIO();
		if (io.ConfigFlags & ImGuiConfigFlags_DockingEnable) {
			ImGuiID dockspace_id = ImGui::GetID("MainEditorDockSpace");
			ImGui::DockSpace(dockspace_id, ImVec2(0.0f, 0.0f), ImGuiDockNodeFlags_None);
		}

		// Draw a menubar
		if (ImGui::BeginMenuBar()) {

			// 'file' menu
			if (ImGui::BeginMenu("file")) {
				if (ImGui::MenuItem("open", "ctrl+o")) MK_TRACE("Ray Tracer", "TODO: make it so that I can open scenes and stuff");
				if (ImGui::MenuItem("close", "ctrl+q")) mk::Application::Terminate();
				ImGui::EndMenu();
			}

			ImGui::EndMenuBar();
		}

        // Draw everything else
        drawControls();
        drawViewport();

	}
	ImGui::PopStyleVar(2);
	ImGui::End();
}


void RayTracer::drawViewport() {

    // create a new ImGui window. early return if it fails
	ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0, 0));
    if (!ImGui::Begin("Viewport")) {
        ImGui::End();
		ImGui::PopStyleVar(1);
        return;
    };

	ImVec2 tabBarOffset = ImGui::GetCursorPos();        // the offset from the tab bar
	auto windowSize = ImGui::GetContentRegionAvail();   // The current (new if it has been changed) size of the viewport/window
	auto viewportSize = maxBound - minBound;            // The cached (old if it has been changed) viewport size

    // check for a viewport update
    if ((viewportSize.x != windowSize.x || viewportSize.y != windowSize.y) && windowSize.x > 0.0f && windowSize.y > 0.0f) {
		config.Width = windowSize.x;
		config.Height = windowSize.y;
		viewportUpdated = true;
	}

	// draw framebuuffer image onto the viewport.
	ImGui::Image(outputTexture->getID(), ImVec2(windowSize.x, windowSize.y), ImVec2(0, 1), ImVec2(1, 0));
    
	// set/update the viewport bounds.
	auto mb = ImGui::GetWindowPos();                    // imgui window position (this is relative to the monitor's topleft for some reason)
	minBound = { mb.x + tabBarOffset.x, mb.y + tabBarOffset.y };
	maxBound = { mb.x + tabBarOffset.x + windowSize.x, mb.y + tabBarOffset.y + windowSize.y };

    // pop the window from ImGui's stack
    ImGui::End();
	ImGui::PopStyleVar(1);
}
void RayTracer::drawControls() {

    // create a new ImGui window. early return if it fails
    if (!ImGui::Begin("Controls")) {
        ImGui::End();
        return;
    };

    // dummy text
    ImGui::Text("TODO: add some controls");

    // pop the window from ImGui's stack
    ImGui::End();
}


vec3 RayTracer::shadePixel(vec2 uv) {

	// return the output color
	return vec3(uv, 0.0f);
}