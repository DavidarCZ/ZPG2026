/**
 * @file Constants.h
 *
 * @author SKL0067
 **/
#pragma once

namespace Settings {
	namespace Window {
		constexpr int WIDTH = 800;
		constexpr int HEIGHT = 800;
		constexpr const char* TITLE = "ZPG";
	}

	namespace Version {
		constexpr bool FORCE_VERSION = false;
		constexpr int MAJOR = 3;
		constexpr int MINOR = 3;
		constexpr bool FORWARD_COMPAT = true;
		constexpr bool CORE_PROFILE = true;
	}

	namespace Camera {
		constexpr float YAW = -90.0f;
		constexpr float PITCH = 0.0f;
		constexpr float SPEED = 2.5f;
		constexpr float SENSITIVITY = 0.1f;
		constexpr float FOV = 45.0f;
		constexpr float NEAR_PLANE = 0.1f;
		constexpr float FAR_PLANE = 200.0f;
	}

	constexpr int MAX_LIGHTS = 64;
	constexpr bool PrintVersionInfo = true;
}
