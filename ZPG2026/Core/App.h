#pragma once

//Include GLAD
#include <glad/gl.h>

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
#include <fstream>
#include <string>
#include <iterator>
#include <iostream>
#include <vector>

//Utils
#include "../Utils/Callbacks.h"
#include "../Utils/Constants.h"

//Additional classes
#include "Window.h"
#include "../Shader/ShaderProgram.h"
#include "../Model/Model3.h"
#include "../Model/Model6.h"

//Models
#include "../models/sphere.h"
#include "../models/triangle.h"
#include "../models/tree.h"
#include "../models/suzi_smooth.h"
#include "../models/rectangle.h"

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
		void prepareShaders();
		void prepareModels();
		void drawAll();

		Window* window;
		ShaderProgram* shaderProgram;
		ShaderProgram* shaderProgram2;
		ShaderProgram* shaderProgram3;
		ShaderProgram* shaderProgram4;
		BaseModel* model;
		BaseModel* model2;
		BaseModel* model3;
		BaseModel* model4;
};

