#pragma once

//Include GLEW
#include <GL/glew.h>

//Include GLFW  
#include <GLFW/glfw3.h>  

//Include GLM  
#include <glm/vec3.hpp> // glm::vec3
#include <glm/vec4.hpp> // glm::vec4
#include <glm/mat4x4.hpp> // glm::mat4
#include <glm/gtc/matrix_transform.hpp> // glm::translate, glm::rotate, glm::scale, glm::perspective
#include <glm/gtc/type_ptr.hpp> // glm::value_ptr

//Include the standard C++ headers  
#include <stdlib.h>
#include <stdio.h>
#include <iostream>

//Utils
#include "Callbacks.h"
#include "Constants.h"

//Additional classes
#include "Window.h"
#include "ShaderProgram.h"

//Models
#include "rectangle.h"
#include "triangle.h"

//Shaders
#include "basic_vertex.h"
#include "yellow_fragment.h"

class App
{
	public:
		App();
		~App();
		void run();
	private:
		void forceVersion(int major, int minor, bool forwardCompatible, bool isCore);
		void printVersionInfo();
		void init();
		void loop();

		Window* window;
		ShaderProgram* shaderProgram;
};

