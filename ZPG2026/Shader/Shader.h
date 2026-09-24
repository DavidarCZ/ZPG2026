#pragma once


//Include GLAD
#include <glad/gl.h>

//Include GLFW
#include <GLFW/glfw3.h>

//Include the standard C++ headers  
#include <stdlib.h>
#include <stdio.h>
#include <iostream>
#include <fstream>

//Utils
#include "../Utils/Constants.h"

class Shader
{
	public:
		Shader();
		~Shader();
		GLuint createShaderFromString(ShaderType type, const char* shaderSource);
		GLuint createShaderFromFile(ShaderType type, const char* shaderFile);
	private:
		ShaderType type;
		const char* shaderSource;
		GLuint shaderID;
		friend class ShaderProgram;
		
};

