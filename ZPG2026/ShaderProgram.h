#pragma once

//Additional classes
#include "Shader.h"

class ShaderProgram
{	
	public:
		ShaderProgram(Shader* vertexShader, Shader* fragmentShader);
		~ShaderProgram();
		void use();
	private:
		Shader* vertexShader;
		Shader* fragmentShader;
		GLuint shaderProgramID;
};

