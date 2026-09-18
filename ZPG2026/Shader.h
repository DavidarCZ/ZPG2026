#pragma once

//Include GLEW
#include <GL/glew.h>

//Include GLFW
#include <GLFW/glfw3.h>

//Include the standard C++ headers  
#include <stdlib.h>
#include <stdio.h>

//Utils
#include "Constants.h"

class Shader
{
	public:
		Shader(ShaderType type, const char* source);
		~Shader();
	private:
		ShaderType type;
		const char* shaderSource;
		GLuint shaderID;
		friend class ShaderProgram;
};

