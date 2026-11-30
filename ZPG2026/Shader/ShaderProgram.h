/**
 * @file ShaderProgram.h
 *
 * @author SKL0067
 **/
#pragma once

#include "Shader.h"

#include <glm/glm.hpp>
#include <vector>

class Material;
class Light;

class ShaderProgram
{
public:
	ShaderProgram(const char* vertexFile, const char* fragmentFile);
	~ShaderProgram();

	void use() const;
	void unuse() const;

	void setUniform(const char* name, int value);
	void setUniform(const char* name, float value);
	void setUniform(const char* name, const glm::vec3& value);
	void setUniform(const char* name, const glm::mat3& value);
	void setUniform(const char* name, const glm::mat4& value);

	void applyMaterial(const Material& material);
	void applyLights(const std::vector<Light*>& lights);

private:
	GLint findUniform(const char* name) const;

	Shader vertexShader;
	Shader fragmentShader;
	GLuint shaderProgramID = 0;
};
