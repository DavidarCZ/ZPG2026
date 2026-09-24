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

//Include Assimp
#include <assimp/Importer.hpp>

//Include ImGui
#include <imgui/imgui.h>
#include <imgui/imgui_impl_glfw.h>
#include <imgui/imgui_impl_opengl3.h>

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

//Models
#include "../Model/RectangleModel.h"
#include "../Model/TriangleModel.h"

//Shaders
#include "../shaders/basic_vertex.h"
#include "../shaders/yellow_fragment.h"
#include "../shaders/red_fragment.h"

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
		ShaderProgram* shaderProgram2;
		BaseModel* rectangleModel;
		BaseModel* triangleModel;
};

