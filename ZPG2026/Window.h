#pragma once

//Include GLEW
#include <GL/glew.h>

//Include GLFW  
#include <GLFW/glfw3.h>

//Include the standard C++ headers
#include <stdlib.h>

//Additional includes
#include "Callbacks.h"

class Window
{
	public:
		Window();
		~Window() = default;
		void createWindow();
		void setCallbacks();
		bool shouldClose();
		void setViewportFromFramebuffer();
		void swapBuffers();
		void destroyWindow();
	private:
		GLFWwindow* window;
};

