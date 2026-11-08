/**
 * @file ShaderProgram.h
 *
 * @author SKL0067
 **/
#pragma once

#include "Shader.h"

#include <glm/glm.hpp>
#include <string>
#include <unordered_map>
#include <vector>

class Material;
class PointLight;

class ShaderProgram
{
	public:
		static constexpr int MAX_LIGHTS = 8;

		ShaderProgram(const char* vertexFile, const char* fragmentFile);
		~ShaderProgram();
		void use() const;
		void unuse() const;

		bool hasUniform(const char* name) const;
		void setUniform(const char* name, int value);
		void setUniform(const char* name, float value);
		void setUniform(const char* name, const glm::vec2& value);
		void setUniform(const char* name, const glm::vec3& value);
		void setUniform(const char* name, const glm::vec4& value);
		void setUniform(const char* name, const glm::mat3& value);
		void setUniform(const char* name, const glm::mat4& value);

		template <typename T>
		void setOptionalUniform(const char* name, const T& value) {
			if (this->hasUniform(name)) {
				this->setUniform(name, value);
			}
		}

		void applyMaterial(const Material& material);
		void applyLights(const std::vector<PointLight*>& lights);
	private:
		GLint findUniform(const char* name) const;
		GLint requireUniform(const char* name) const;

		Shader vertexShader;
		Shader fragmentShader;
		GLuint shaderProgramID = 0;
		mutable std::unordered_map<std::string, GLint> uniformLocations;
};
