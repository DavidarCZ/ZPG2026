/**
 * @file ShaderProgram.cpp
 *
 * @author SKL0067
 **/
#include "ShaderProgram.h"

#include "../Material/Material.h"
#include "../Light/PointLight.h"
#include <glm/gtc/type_ptr.hpp>
#include <stdexcept>

ShaderProgram::ShaderProgram(const char* vertexFile, const char* fragmentFile)
	: vertexShader(ShaderType::VERTEX, vertexFile),
	  fragmentShader(ShaderType::FRAGMENT, fragmentFile)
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
		std::vector<GLchar> infoLog(static_cast<size_t>(infoLogLength) + 1);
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
	auto cached = this->uniformLocations.find(name);
	if (cached != this->uniformLocations.end()) {
		return cached->second;
	}

	const GLint location = glGetUniformLocation(this->shaderProgramID, name);
	this->uniformLocations.emplace(name, location);
	return location;
}

GLint ShaderProgram::requireUniform(const char* name) const
{
	const GLint location = this->findUniform(name);
	if (location == -1) {
		throw std::runtime_error(std::string("Uniform ") + name + " not found in shader program " + std::to_string(this->shaderProgramID));
	}
	return location;
}

bool ShaderProgram::hasUniform(const char* name) const
{
	return this->findUniform(name) != -1;
}

void ShaderProgram::setUniform(const char* name, int value)
{
	this->use();
	glUniform1i(this->requireUniform(name), value);
}

void ShaderProgram::setUniform(const char* name, float value)
{
	this->use();
	glUniform1f(this->requireUniform(name), value);
}

void ShaderProgram::setUniform(const char* name, const glm::vec2& value)
{
	this->use();
	glUniform2fv(this->requireUniform(name), 1, glm::value_ptr(value));
}

void ShaderProgram::setUniform(const char* name, const glm::vec3& value)
{
	this->use();
	glUniform3fv(this->requireUniform(name), 1, glm::value_ptr(value));
}

void ShaderProgram::setUniform(const char* name, const glm::vec4& value)
{
	this->use();
	glUniform4fv(this->requireUniform(name), 1, glm::value_ptr(value));
}

void ShaderProgram::setUniform(const char* name, const glm::mat3& value)
{
	this->use();
	glUniformMatrix3fv(this->requireUniform(name), 1, GL_FALSE, glm::value_ptr(value));
}

void ShaderProgram::setUniform(const char* name, const glm::mat4& value)
{
	this->use();
	glUniformMatrix4fv(this->requireUniform(name), 1, GL_FALSE, glm::value_ptr(value));
}

void ShaderProgram::applyMaterial(const Material& material)
{
	this->setOptionalUniform("objectColor", material.getColor());
	this->setOptionalUniform("colorMode", static_cast<int>(material.getColorSource()));
	this->setOptionalUniform("material.ambient", material.getAmbient());
	this->setOptionalUniform("material.diffuse", material.getDiffuse());
	this->setOptionalUniform("material.specular", material.getSpecular());
	this->setOptionalUniform("material.shininess", material.getShininess());
}

void ShaderProgram::applyLights(const std::vector<PointLight*>& lights)
{
	struct LightUniformNames { std::string position, color, constant, linear, quadratic; };
	static const std::vector<LightUniformNames> names = [] {
		std::vector<LightUniformNames> result;
		for (int i = 0; i < MAX_LIGHTS; i++) {
			const std::string prefix = "lights[" + std::to_string(i) + "].";
			result.push_back({ prefix + "position", prefix + "color", prefix + "constant", prefix + "linear", prefix + "quadratic" });
		}
		return result;
	}();

	const int count = static_cast<int>(lights.size()) < MAX_LIGHTS ? static_cast<int>(lights.size()) : MAX_LIGHTS;
	this->setOptionalUniform("lightCount", count);

	for (int i = 0; i < count; i++) {
		const PointLight* light = lights[i];
		this->setOptionalUniform(names[i].position.c_str(), light->getPosition());
		this->setOptionalUniform(names[i].color.c_str(), light->getEmittedColor());
		this->setOptionalUniform(names[i].constant.c_str(), light->getAttenuation().constant);
		this->setOptionalUniform(names[i].linear.c_str(), light->getAttenuation().linear);
		this->setOptionalUniform(names[i].quadratic.c_str(), light->getAttenuation().quadratic);
	}
}
