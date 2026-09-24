#pragma once

#include <array>
#include <core.hpp>

namespace mk {

	class Application;

    //=============== KEYCODES ==============
	constexpr i32 KEY_SPACE						= 32;
	constexpr i32 KEY_APOSTROPHE				= 39;
	constexpr i32 KEY_COMMA						= 44;
	constexpr i32 KEY_MINUS						= 45;
	constexpr i32 KEY_PERIOD					= 46;
	constexpr i32 KEY_SLASH						= 47;
	constexpr i32 KEY_0							= 48;
	constexpr i32 KEY_1							= 49;
	constexpr i32 KEY_2							= 50;
	constexpr i32 KEY_3							= 51;
	constexpr i32 KEY_4							= 52;
	constexpr i32 KEY_5							= 53;
	constexpr i32 KEY_6							= 54;
	constexpr i32 KEY_7							= 55;
	constexpr i32 KEY_8							= 56;
	constexpr i32 KEY_9							= 57;
	constexpr i32 KEY_SEMICOLON					= 59;
	constexpr i32 KEY_EQUAL						= 61;
	constexpr i32 KEY_A							= 65;
	constexpr i32 KEY_B							= 66;
	constexpr i32 KEY_C							= 67;
	constexpr i32 KEY_D							= 68;
	constexpr i32 KEY_E							= 69;
	constexpr i32 KEY_F							= 70;
	constexpr i32 KEY_G							= 71;
	constexpr i32 KEY_H							= 72;
	constexpr i32 KEY_I							= 73;
	constexpr i32 KEY_J							= 74;
	constexpr i32 KEY_K							= 75;
	constexpr i32 KEY_L							= 76;
	constexpr i32 KEY_M							= 77;
	constexpr i32 KEY_N							= 78;
	constexpr i32 KEY_O							= 79;
	constexpr i32 KEY_P							= 80;
	constexpr i32 KEY_Q							= 81;
	constexpr i32 KEY_R							= 82;
	constexpr i32 KEY_S							= 83;
	constexpr i32 KEY_T							= 84;
	constexpr i32 KEY_U							= 85;
	constexpr i32 KEY_V							= 86;
	constexpr i32 KEY_W							= 87;
	constexpr i32 KEY_X							= 88;
	constexpr i32 KEY_Y							= 89;
	constexpr i32 KEY_Z							= 90;
	constexpr i32 KEY_LEFT_BRACKET				= 91;
	constexpr i32 KEY_BACKSLASH					= 92;
	constexpr i32 KEY_RIGHT_BRACKET				= 93;
	constexpr i32 KEY_GRAVE_ACCENT				= 96;
	constexpr i32 KEY_WORLD_1					= 161;
	constexpr i32 KEY_WORLD_2					= 162;

	constexpr i32 KEY_ESCAPE					= 256;
	constexpr i32 KEY_ENTER						= 257;
	constexpr i32 KEY_TAB						= 258;
	constexpr i32 KEY_BACKSPACE					= 259;
	constexpr i32 KEY_INSERT					= 260;
	constexpr i32 KEY_DELETE					= 261;
	constexpr i32 KEY_RIGHT						= 262;
	constexpr i32 KEY_LEFT						= 263;
	constexpr i32 KEY_DOWN						= 264;
	constexpr i32 KEY_UP						= 265;
	constexpr i32 KEY_PAGE_UP					= 266;
	constexpr i32 KEY_PAGE_DOWN					= 267;
	constexpr i32 KEY_HOME						= 268;
	constexpr i32 KEY_END						= 269;
	constexpr i32 KEY_CAPS_LOCK					= 280;
	constexpr i32 KEY_SCROLL_LOCK				= 281;
	constexpr i32 KEY_NUM_LOCK					= 282;
	constexpr i32 KEY_PRINT_SCREEN				= 283;
	constexpr i32 KEY_PAUSE						= 284;
	constexpr i32 KEY_F1						= 290;
	constexpr i32 KEY_F2						= 291;
	constexpr i32 KEY_F3						= 292;
	constexpr i32 KEY_F4						= 293;
	constexpr i32 KEY_F5						= 294;
	constexpr i32 KEY_F6						= 295;
	constexpr i32 KEY_F7						= 296;
	constexpr i32 KEY_F8						= 297;
	constexpr i32 KEY_F9						= 298;
	constexpr i32 KEY_F10						= 299;
	constexpr i32 KEY_F11						= 300;
	constexpr i32 KEY_F12						= 301;
	constexpr i32 KEY_F13						= 302;
	constexpr i32 KEY_F14						= 303;
	constexpr i32 KEY_F15						= 304;
	constexpr i32 KEY_F16						= 305;
	constexpr i32 KEY_F17						= 306;
	constexpr i32 KEY_F18						= 307;
	constexpr i32 KEY_F19						= 308;
	constexpr i32 KEY_F20						= 309;
	constexpr i32 KEY_F21						= 310;
	constexpr i32 KEY_F22						= 311;
	constexpr i32 KEY_F23						= 312;
	constexpr i32 KEY_F24						= 313;
	constexpr i32 KEY_F25						= 314;
	constexpr i32 KEY_KP_0						= 320;
	constexpr i32 KEY_KP_1						= 321;
	constexpr i32 KEY_KP_2						= 322;
	constexpr i32 KEY_KP_3						= 323;
	constexpr i32 KEY_KP_4						= 324;
	constexpr i32 KEY_KP_5						= 325;
	constexpr i32 KEY_KP_6						= 326;
	constexpr i32 KEY_KP_7						= 327;
	constexpr i32 KEY_KP_8						= 328;
	constexpr i32 KEY_KP_9						= 329;
	constexpr i32 KEY_KP_DECIMAL				= 330;
	constexpr i32 KEY_KP_DIVIDE					= 331;
	constexpr i32 KEY_KP_MULTIPLY				= 332;
	constexpr i32 KEY_KP_SUBTRACT				= 333;
	constexpr i32 KEY_KP_ADD					= 334;
	constexpr i32 KEY_KP_ENTER					= 335;
	constexpr i32 KEY_KP_EQUAL					= 336;
	constexpr i32 KEY_LEFT_SHIFT				= 340;
	constexpr i32 KEY_LEFT_CTRL					= 341;
	constexpr i32 KEY_LEFT_ALT					= 342;
	constexpr i32 KEY_LEFT_CMD					= 343;
	constexpr i32 KEY_RIGHT_SHIFT				= 344;
	constexpr i32 KEY_RIGHT_CTRL				= 345;
	constexpr i32 KEY_RIGHT_ALT					= 346;
	constexpr i32 KEY_RIGHT_CMD					= 347;
	constexpr i32 KEY_MENU						= 348;

	constexpr i32 KEY_LAST						= 348;  // KEY_MENU;


	//=============== MOUSESCODES ==============
	constexpr i32 MOUSE_BUTTON_1				= 0;
	constexpr i32 MOUSE_BUTTON_2				= 1;
	constexpr i32 MOUSE_BUTTON_3				= 2;
	constexpr i32 MOUSE_BUTTON_4				= 3;
	constexpr i32 MOUSE_BUTTON_5				= 4;
	constexpr i32 MOUSE_BUTTON_6				= 5;
	constexpr i32 MOUSE_BUTTON_7				= 6;
	constexpr i32 MOUSE_BUTTON_8				= 7;

	constexpr i32 MOUSE_BUTTON_LAST				= 7;	// MOUSE_BUTTON_8;

	constexpr i32 MOUSE_BUTTON_LEFT				= 0;	// MOUSE_BUTTON_1;
	constexpr i32 MOUSE_BUTTON_RIGHT			= 1;	// MOUSE_BUTTON_2;
	constexpr i32 MOUSE_BUTTON_MIDDLE			= 2;	// MOUSE_BUTTON_3;


	//============ JOYSTICKCODES ===========
	constexpr i32 JOYSTICK_1					= 0;
	constexpr i32 JOYSTICK_2					= 1;
	constexpr i32 JOYSTICK_3					= 2;
	constexpr i32 JOYSTICK_4					= 3;
	constexpr i32 JOYSTICK_5					= 4;
	constexpr i32 JOYSTICK_6					= 5;
	constexpr i32 JOYSTICK_7					= 6;
	constexpr i32 JOYSTICK_8					= 7;
	constexpr i32 JOYSTICK_9					= 8;
	constexpr i32 JOYSTICK_10					= 9;
	constexpr i32 JOYSTICK_11					= 10;
	constexpr i32 JOYSTICK_12					= 11;
	constexpr i32 JOYSTICK_13					= 12;
	constexpr i32 JOYSTICK_14					= 13;
	constexpr i32 JOYSTICK_15					= 14;
	constexpr i32 JOYSTICK_16					= 15;

	constexpr i32 JOYSTICK_LAST					= 15;	// JOYSTICK_16;



	
	// ============ INPUT INTERFACE ============

	static constexpr f64 DoubleClickTime = 0.15;		// The largest time interval between a double-click.

	enum class MouseMode : u8 {
		NORMAL,
		HIDDEN,
		CAPTURED
	};

	class Input {
		friend class Application;
	public:
		static void Init();
		static void Shutdown();
		static void Update();

		static bool IsKeyPressed(i32 key);
		static bool IsKeyJustPressed(i32 key);
		static bool IsKeyJustReleased(i32 key);

		static bool IsMousePressed(i32 btn);
		static bool IsMouseJustPressed(i32 btn);
		static bool IsMouseJustReleased(i32 btn);

		static bool IsMouseDoubleClicked(i32 btn);
		static vec2 GetMousePos();
		static vec2 GetMouseDelta();
		static void SetMouseMode(MouseMode mode);

		static vec2 GetMouseScroll();

	private:
		static void SetMouseScroll(f32 x, f32 y);

	private:
		Input() = default;
		static Input* m_instance;

		std::array<bool, (KEY_LAST - KEY_SPACE)> current_key_state;
		std::array<bool, (KEY_LAST - KEY_SPACE)> previous_key_state;
		std::array<f64, (KEY_LAST - KEY_SPACE)> time_since_key_just_pressed;
		std::array<f64, (KEY_LAST - KEY_SPACE)> time_since_key_just_released;

		std::array<bool, (MOUSE_BUTTON_LAST)> current_mouse_state;
		std::array<bool, (MOUSE_BUTTON_LAST)> previous_mouse_state;
		std::array<f64, (MOUSE_BUTTON_LAST)> time_since_mouse_just_pressed;
		std::array<f64, (MOUSE_BUTTON_LAST)> time_since_mouse_just_released;

		vec2 oldMousePos = { 0.0f, 0.0f };
		vec2 deltaMousePos = { 0.0f, 0.0f };

		u32 scrollTick = 0;
		vec2 mouseScroll = { 0.0f, 0.0f };

	};

} // mk