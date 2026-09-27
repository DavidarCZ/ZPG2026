#pragma once

namespace Settings {
	namespace Window {
		constexpr int WIDTH = 800;
		constexpr int HEIGHT = 600;
		constexpr const char* TITLE = "ZPG";
	}

	namespace Version {
		constexpr bool FORCE_VERSION = false;
		constexpr int MAJOR = 3;
		constexpr int MINOR = 3;
		constexpr bool FORWARD_COMPAT = true;
		constexpr bool CORE_PROFILE = true;
	}

	constexpr bool PrintVersionInfo = true;
	constexpr bool BindCallbacks = true;
}

enum class ShaderType {
	VERTEX,
	FRAGMENT
};

