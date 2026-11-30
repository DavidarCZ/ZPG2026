/**
 * @file Shader.h
 *
 * @author SKL0067
 **/
#pragma once

#include <glad/gl.h>

class Shader
{
public:
	Shader(GLenum shaderType, const char* shaderFile);
	~Shader();
	void attachItself(GLuint programID) const;

private:
	GLuint shaderID = 0;
};
