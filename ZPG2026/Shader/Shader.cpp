/**
 * @file Shader.cpp
 *
 * @author SKL0067
 **/
#include "Shader.h"

#include <fstream>
#include <iterator>
#include <stdexcept>
#include <string>

Shader::Shader(ShaderType type, const char* shaderFile)
{
	std::ifstream file(shaderFile);
	if (!file.is_open()) {
		throw std::runtime_error(std::string("Unable to open shader file ") + shaderFile);
	}
	const std::string shaderCode((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());

	this->shaderID = glCreateShader(type == ShaderType::VERTEX ? GL_VERTEX_SHADER : GL_FRAGMENT_SHADER);
	if (this->shaderID == 0) {
		throw std::runtime_error("Unable to create shader.");
	}

	const char* shaderSource = shaderCode.c_str();
	glShaderSource(this->shaderID, 1, &shaderSource, nullptr);
	glCompileShader(this->shaderID);

	GLint success;
	glGetShaderiv(this->shaderID, GL_COMPILE_STATUS, &success);
	if (!success) {
		char infoLog[1024];
		glGetShaderInfoLog(this->shaderID, sizeof(infoLog), nullptr, infoLog);
		glDeleteShader(this->shaderID);
		throw std::runtime_error(std::string("Shader ") + shaderFile + " failed to compile:\n" + infoLog);
	}
}

Shader::~Shader()
{
	glDeleteShader(this->shaderID);
}

void Shader::attachItself(GLuint programID) const
{
	glAttachShader(programID, this->shaderID);
}
