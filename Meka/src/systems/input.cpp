
#include <utils.hpp>
#include <systems/input.hpp>
#include <systems/window.hpp>

namespace mk {

	// ========================================================================================================	//
	//                                               STATIC DATA                                                //
	// ======================================================================================================== //

	namespace {

		// The largest time between a valid double-click
		static constexpr f64 DoubleClickTime = 0.15;

		// The input's static state
		struct State {

			b8 initialized = false;													// has input been initialized???

			std::array<bool, (KEY_LAST - KEY_SPACE)> current_key_state;				// the state of every supported key (current frame)
			std::array<bool, (KEY_LAST - KEY_SPACE)> previous_key_state;			// the state of every supported key (previous frame)
			std::array<f64, (KEY_LAST - KEY_SPACE)> time_since_key_just_pressed;	// the time since a button press was registered for every key
			std::array<f64, (KEY_LAST - KEY_SPACE)> time_since_key_just_released;	// the time since a button release was registered for every key

			std::array<bool, (MOUSE_BUTTON_LAST)> current_mouse_state;				// the state of every supported mouse button (current frame)
			std::array<bool, (MOUSE_BUTTON_LAST)> previous_mouse_state;				// the state of every supported mouse button (previous frame)
			std::array<f64, (MOUSE_BUTTON_LAST)> time_since_mouse_just_pressed;		// the time since a button press was registered for every mouse button
			std::array<f64, (MOUSE_BUTTON_LAST)> time_since_mouse_just_released;	// the time since a button release was registered for every mouse button

			vec2 oldMousePos = { 0.0f, 0.0f };										// the mouse position (previous frame)
			vec2 deltaMousePos = { 0.0f, 0.0f };									// the mouse position delta

			u32 scrollTick = 0;														// the number of registered mouse scroll events. if 0, mouseScroll should be resetted							
			vec2 mouseScroll = { 0.0f, 0.0f };										// mouse scroll direction

		};

		// Returns the application's static state
		State& state() {
			static State s;
			return s;
		}

		// Is the application initialized???
		bool initialized() {
			return state().initialized;
		}
	}

	// ========================================================================================================	//
	//                                                 INPUT STUFF                                              //
	// ======================================================================================================== //

	void Input::Init() {
		if (!initialized()) return;
		auto& s = state();
		s.initialized = false;

		// Set the default key states
		for (u64 i = KEY_SPACE; i < (KEY_LAST - KEY_SPACE); i++) {
			s.previous_key_state[i] = false;
			s.current_key_state[i] = false;
			s.time_since_key_just_released[i] = 0.0;
			s.time_since_key_just_released[i] = 0.0;
		}

		// Set the default key states
		for (u64 i = MOUSE_BUTTON_1; i < (MOUSE_BUTTON_LAST); i++) {
			s.previous_mouse_state[i] = false;
			s.current_mouse_state[i] = false;
			s.time_since_mouse_just_released[i] = 0.0;
			s.time_since_mouse_just_released[i] = 0.0;
		}
	}
	void Input::Shutdown() {
		if (!initialized()) return;
		auto& s = state();
		s.initialized = false;
	}
	void Input::Update() {
		if (!initialized()) return;
		auto& s = state();

		// poll events
		glfwPollEvents();

		// update mouse data.
		vec2 newMousePos = GetMousePos();
		s.deltaMousePos = newMousePos - s.oldMousePos;
		s.oldMousePos = newMousePos;

		if (s.scrollTick != 0) {
			s.scrollTick -= 1;
		}
		else {
			s.mouseScroll.x = s.mouseScroll.y = 0.0f;
		}

		// update the keyboard states.
		s.previous_key_state = s.current_key_state;
		for (u64 key = 0; key < (KEY_LAST - KEY_SPACE); key++) {
			s.current_key_state[key] = (glfwGetKey(Window::GetNative(), (key + KEY_SPACE)) == GLFW_PRESS || glfwGetKey(Window::GetNative(), (key + KEY_SPACE)) == GLFW_REPEAT);

			// if just pressed
			if (s.current_key_state[key] && !s.previous_key_state[key]) {
				s.time_since_key_just_pressed[key] = glfwGetTime();
			}

			// if just released
			if (!s.current_key_state[key] && s.previous_key_state[key]) {
				s.time_since_key_just_released[key] = glfwGetTime();
			}
		}

		// update the mouse states.
		s.previous_mouse_state = s.current_mouse_state;
		for (u32 btn = 0; btn < MOUSE_BUTTON_LAST; btn++) {
			s.current_mouse_state[btn] = (glfwGetMouseButton(Window::GetNative(), btn) == GLFW_PRESS || glfwGetMouseButton(Window::GetNative(), btn) == GLFW_REPEAT);

			// if just pressed
			if (s.current_mouse_state[btn] && !s.previous_mouse_state[btn]) {
				s.time_since_mouse_just_pressed[btn] = glfwGetTime();
			}

			// if just released
			if (!s.current_mouse_state[btn] && s.previous_mouse_state[btn]) {
				s.time_since_mouse_just_released[btn] = glfwGetTime();
			}
		}
	}

	bool Input::IsKeyPressed(i32 key) {
		if (!initialized()) return false;
		auto& s = state();
		return s.current_key_state[key - KEY_SPACE];
	}
	bool Input::IsKeyJustPressed(i32 key) {
		if (!initialized()) return false;
		auto& s = state();
		return (s.current_key_state[key - KEY_SPACE] && !s.previous_key_state[key - KEY_SPACE]);
	}
	bool Input::IsKeyJustReleased(i32 key) {
		if (!initialized()) return false;
		auto& s = state();
		return (!s.current_key_state[key - KEY_SPACE] && s.previous_key_state[key - KEY_SPACE]);
	}

	bool Input::IsMousePressed(i32 btn) {
		if (!initialized()) return false;
		auto& s = state();
		return s.current_mouse_state[btn];
	}
	bool Input::IsMouseJustPressed(i32 btn) {
		if (!initialized()) return false;
		auto& s = state();
		return (s.current_mouse_state[btn] && !s.previous_mouse_state[btn]);
	}
	bool Input::IsMouseJustReleased(i32 btn) {
		if (!initialized()) return false;
		auto& s = state();
		return (!s.current_mouse_state[btn] && s.previous_mouse_state[btn]);
	}

	bool Input::IsMouseDoubleClicked(i32 btn) {
		if (!initialized()) return false;
		auto& s = state();

		if (IsMouseJustPressed(btn)) {
			f64 time_elapsed = s.time_since_mouse_just_released[btn];
			return (time_elapsed < DoubleClickTime);
		}

		return false;
	}
	vec2 Input::GetMousePos() {
		if (!initialized()) return vec2(0.0f);
		auto& s = state();

		f64 x, y;
		glfwGetCursorPos(Window::GetNative(), &x, &y);
		return vec2(x, y);
	}
	vec2 Input::GetMouseDelta() {
		return initialized() ? state().deltaMousePos : vec2(0.0f);
	}
	void Input::SetMouseMode(MouseMode mode) {
		if (!initialized()) return;
		auto& s = state();

		GLFWwindow* window = Window::GetNative();
		MK_ASSERT(window, "Input", "Window pointer is null!");

		switch (mode) {
		case MouseMode::NORMAL:		glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);	break;
		case MouseMode::HIDDEN:		glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_HIDDEN);	break;
		case MouseMode::CAPTURED:	glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED); break;
		default: break;
		}
	}

	vec2 Input::GetMouseScroll() {
		return initialized() ? state().mouseScroll : vec2(0.0f);
	}
	void Input::SetMouseScroll(f32 x, f32 y) {
		if (!initialized()) return;
		auto& s = state();

		s.mouseScroll.x = x;
		s.mouseScroll.y = y;
		s.scrollTick += 1;
	}

} // mk