#pragma once


//Include GLAD
#include <glad/gl.h>

//Include GLFW  
#include <GLFW/glfw3.h>

//Include the standard C++ headers
#include <stdlib.h>
#include <stdio.h>
#include <iostream>

//Additional includes
#include "../Utils/Callbacks.h"
#include "../Utils/Constants.h"

class Window
{
	public:
		Window();
		~Window();
		void createWindow();
		void setCallbacks();
		bool shouldClose();
		void setViewportFromFramebuffer();
		void swapBuffers();
		void destroyWindow();
	private:
		GLFWwindow* window;
		int width;
		int height;
};

