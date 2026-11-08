/**
 * @file Shader.h
 *
 * @author SKL0067
 **/
#pragma once

#include <glad/gl.h>

enum class ShaderType {
	VERTEX,
	FRAGMENT
};

class Shader
{
	public:
		Shader(ShaderType type, const char* shaderFile);
		~Shader();
		void attachItself(GLuint programID) const;
	private:
		GLuint shaderID = 0;
};
