#pragma once

//Additional classes
#include "Shader.h"

class ShaderProgram
{	
	public:
		ShaderProgram(Shader* vertexShader, Shader* fragmentShader);
		~ShaderProgram();
		ShaderProgram(const char* vertexFile, const char* fragmentFile);
		void use();
	private:
		Shader* vertexShader;
		Shader* fragmentShader;
		GLuint shaderProgramID;
};

