/**
 * @file DirectionalLight.h
 *
 * @author SKL0067
 **/
#pragma once

#include "Light.h"
#include <glm/glm.hpp>

class DirectionalLight : public Light
{
public:
	DirectionalLight(const glm::vec3& direction, const glm::vec3& color = glm::vec3(1.0f), float intensity = 1.0f)
		: Light(color, intensity), direction(glm::normalize(direction)) {}

	const glm::vec3& getDirection() const { return direction; }
	void setDirection(const glm::vec3& newDirection) { direction = glm::normalize(newDirection); }

	void upload(ShaderProgram& program, const std::string& name) const override {
		Light::upload(program, name);
		program.setUniform((name + "type").c_str(), static_cast<int>(LightType::DIRECTIONAL));
		program.setUniform((name + "direction").c_str(), direction);
	}

private:
	glm::vec3 direction;
};
