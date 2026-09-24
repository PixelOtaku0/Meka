
#include <utils.hpp>
#include <systems/input.hpp>
#include <systems/window.hpp>

namespace mk {

	// initialize global instance
	Input* Input::m_instance = nullptr;


	void Input::Init() {
		if (m_instance == nullptr) {
			m_instance = new Input();

			// Set the default keyboard and mouse states.
			for (u64 i = KEY_SPACE; i < (KEY_LAST - KEY_SPACE); i++) {
				m_instance->previous_key_state[i] = false;
				m_instance->current_key_state[i] = false;
				m_instance->time_since_key_just_released[i] = 0.0;
				m_instance->time_since_key_just_released[i] = 0.0;
			}

			for (u64 i = MOUSE_BUTTON_1; i < (MOUSE_BUTTON_LAST); i++) {
				m_instance->previous_mouse_state[i] = false;
				m_instance->current_mouse_state[i] = false;
				m_instance->time_since_mouse_just_released[i] = 0.0;
				m_instance->time_since_mouse_just_released[i] = 0.0;
			}
		}
	}
	void Input::Shutdown() {
		if (m_instance) {
			delete m_instance;
			m_instance = nullptr;
		}
	}
	void Input::Update() {
		if (m_instance) {

			// poll events
			glfwPollEvents();

			// update mouse data.
			vec2 newMousePos = GetMousePos();
			m_instance->deltaMousePos = newMousePos - m_instance->oldMousePos;
			m_instance->oldMousePos = newMousePos;

			if (m_instance->scrollTick != 0) {
				m_instance->scrollTick -= 1;
			}
			else {
				m_instance->mouseScroll.x = m_instance->mouseScroll.y = 0.0f;
			}


			// update the keyboard states.
			m_instance->previous_key_state = m_instance->current_key_state;
			for (u64 key = 0; key < (KEY_LAST - KEY_SPACE); key++) {
				m_instance->current_key_state[key] = (glfwGetKey(Window::GetNative(), (key + KEY_SPACE)) == GLFW_PRESS || glfwGetKey(Window::GetNative(), (key + KEY_SPACE)) == GLFW_REPEAT);

				// if just pressed
				if (m_instance->current_key_state[key] && !m_instance->previous_key_state[key]) {
					m_instance->time_since_key_just_pressed[key] = glfwGetTime();
				}

				// if just released
				if (!m_instance->current_key_state[key] && m_instance->previous_key_state[key]) {
					m_instance->time_since_key_just_released[key] = glfwGetTime();
				}
			}


			// update the mouse states.
			m_instance->previous_mouse_state = m_instance->current_mouse_state;
			for (u32 btn = 0; btn < MOUSE_BUTTON_LAST; btn++) {
				m_instance->current_mouse_state[btn] = (glfwGetMouseButton(Window::GetNative(), btn) == GLFW_PRESS || glfwGetMouseButton(Window::GetNative(), btn) == GLFW_REPEAT);

				// if just pressed
				if (m_instance->current_mouse_state[btn] && !m_instance->previous_mouse_state[btn]) {
					m_instance->time_since_mouse_just_pressed[btn] = glfwGetTime();
				}

				// if just released
				if (!m_instance->current_mouse_state[btn] && m_instance->previous_mouse_state[btn]) {
					m_instance->time_since_mouse_just_released[btn] = glfwGetTime();
				}
			}
		}
	}

	bool Input::IsKeyPressed(i32 key) {
		return m_instance->current_key_state[key - KEY_SPACE];
	}
	bool Input::IsKeyJustPressed(i32 key) {
		return (m_instance->current_key_state[key - KEY_SPACE] && !m_instance->previous_key_state[key - KEY_SPACE]);
	}
	bool Input::IsKeyJustReleased(i32 key) {
		return (!m_instance->current_key_state[key - KEY_SPACE] && m_instance->previous_key_state[key - KEY_SPACE]);
	}

	bool Input::IsMousePressed(i32 btn) {
		return m_instance->current_mouse_state[btn];
	}
	bool Input::IsMouseJustPressed(i32 btn) {
		return (m_instance->current_mouse_state[btn] && !m_instance->previous_mouse_state[btn]);
	}
	bool Input::IsMouseJustReleased(i32 btn) {
		return (!m_instance->current_mouse_state[btn] && m_instance->previous_mouse_state[btn]);
	}

	bool Input::IsMouseDoubleClicked(i32 btn) {
		if (IsMouseJustPressed(btn)) {
			f64 time_elapsed = m_instance->time_since_mouse_just_released[btn];
			return (time_elapsed < DoubleClickTime);
		}
		return false;
	}
	vec2 Input::GetMousePos() {
		f64 x, y;
		glfwGetCursorPos(Window::GetNative(), &x, &y);
		return vec2(x, y);
	}
	vec2 Input::GetMouseDelta() {
		if (m_instance) {
			return m_instance->deltaMousePos;
		}
		return vec2(0.0f);
	}
	void Input::SetMouseMode(MouseMode mode) {
		if (m_instance) {
			GLFWwindow* window = Window::GetNative();
			ASSERT(window, "Window pointer is null!");

			switch (mode) {
			case MouseMode::NORMAL:		glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);	break;
			case MouseMode::HIDDEN:		glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_HIDDEN);	break;
			case MouseMode::CAPTURED:	glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED); break;

			default: break;
			}
		}
	}

	vec2 Input::GetMouseScroll() {
		if (m_instance) {
			return m_instance->mouseScroll;
		}
		return { 0.0f, 0.0f };
	}
	void Input::SetMouseScroll(f32 x, f32 y) {
		if (m_instance) {
			m_instance->mouseScroll.x = x;
			m_instance->mouseScroll.y = y;
			m_instance->scrollTick = 1;
		}
	}

} // mk