/**
 * @file ShaderProgram.cpp
 *
 * @author SKL0067
 **/
#include "ShaderProgram.h"

#include "../Material/Material.h"
#include "../Light/Light.h"
#include "../Utils/Constants.h"
#include <glm/gtc/type_ptr.hpp>
#include <stdexcept>
#include <string>

ShaderProgram::ShaderProgram(const char* vertexFile, const char* fragmentFile)
	: vertexShader(GL_VERTEX_SHADER, vertexFile),
	  fragmentShader(GL_FRAGMENT_SHADER, fragmentFile)
{
	this->shaderProgramID = glCreateProgram();
	if (this->shaderProgramID == 0) {
		throw std::runtime_error("Unable to create shader program.");
	}

	this->vertexShader.attachItself(this->shaderProgramID);
	this->fragmentShader.attachItself(this->shaderProgramID);
	glLinkProgram(this->shaderProgramID);

	GLint status;
	glGetProgramiv(this->shaderProgramID, GL_LINK_STATUS, &status);
	if (status == GL_FALSE) {
		GLint infoLogLength = 0;
		glGetProgramiv(this->shaderProgramID, GL_INFO_LOG_LENGTH, &infoLogLength);
		std::vector<GLchar> infoLog(infoLogLength + 1);
		glGetProgramInfoLog(this->shaderProgramID, infoLogLength, nullptr, infoLog.data());
		glDeleteProgram(this->shaderProgramID);
		throw std::runtime_error(std::string("Linking ") + vertexFile + " + " + fragmentFile + " failed:\n" + infoLog.data());
	}
}

ShaderProgram::~ShaderProgram()
{
	glDeleteProgram(this->shaderProgramID);
}

void ShaderProgram::use() const
{
	glUseProgram(this->shaderProgramID);
}

void ShaderProgram::unuse() const
{
	glUseProgram(0);
}

GLint ShaderProgram::findUniform(const char* name) const
{
	GLint location = glGetUniformLocation(this->shaderProgramID, name);
	if (location != -1) {
		this->use();
	}
	return location;
}

void ShaderProgram::setUniform(const char* name, int value)
{
	GLint location = this->findUniform(name);
	if (location != -1) {
		glUniform1i(location, value);
	}
}

void ShaderProgram::setUniform(const char* name, float value)
{
	GLint location = this->findUniform(name);
	if (location != -1) {
		glUniform1f(location, value);
	}
}

void ShaderProgram::setUniform(const char* name, const glm::vec3& value)
{
	GLint location = this->findUniform(name);
	if (location != -1) {
		glUniform3fv(location, 1, glm::value_ptr(value));
	}
}

void ShaderProgram::setUniform(const char* name, const glm::mat3& value)
{
	GLint location = this->findUniform(name);
	if (location != -1) {
		glUniformMatrix3fv(location, 1, GL_FALSE, glm::value_ptr(value));
	}
}

void ShaderProgram::setUniform(const char* name, const glm::mat4& value)
{
	GLint location = this->findUniform(name);
	if (location != -1) {
		glUniformMatrix4fv(location, 1, GL_FALSE, glm::value_ptr(value));
	}
}

void ShaderProgram::applyMaterial(const Material& material)
{
	this->setUniform("objectColor", material.getColor());
	this->setUniform("colorMode", static_cast<int>(material.getColorSource()));
	this->setUniform("material.ambient", material.getAmbient());
	this->setUniform("material.diffuse", material.getDiffuse());
	this->setUniform("material.specular", material.getSpecular());
	this->setUniform("material.shininess", material.getShininess());
}

void ShaderProgram::applyLights(const std::vector<Light*>& lights)
{
	int count = 0;
	for (Light* light : lights) {
		if (!light->isEnabled() || count >= Settings::MAX_LIGHTS) {
			continue;
		}
		light->upload(*this, "lights[" + std::to_string(count) + "].");
		count++;
	}
	this->setUniform("lightCount", count);
}
