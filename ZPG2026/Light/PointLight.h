/**
 * @file PointLight.h
 *
 * @author SKL0067
 **/
#pragma once

#include "Light.h"
#include <glm/vec3.hpp>

struct Attenuation
{
	float constant = 1.0f;
	float linear = 0.0f;
	float quadratic = 0.0f;
};

class PointLight : public Light
{
public:
	PointLight(const glm::vec3& position = glm::vec3(0.0f), const glm::vec3& color = glm::vec3(1.0f), float intensity = 1.0f,
		const Attenuation& attenuation = Attenuation())
		: Light(color, intensity), position(position), attenuation(attenuation) {}

	const glm::vec3& getPosition() const { return position; }
	const Attenuation& getAttenuation() const { return attenuation; }

	void setPosition(const glm::vec3& newPosition) { position = newPosition; }
	void setAttenuation(const Attenuation& newAttenuation) { attenuation = newAttenuation; }

	void upload(ShaderProgram& program, const std::string& name) const override {
		Light::upload(program, name);
		program.setUniform((name + "type").c_str(), static_cast<int>(LightType::POINT));
		program.setUniform((name + "position").c_str(), position);
		program.setUniform((name + "constant").c_str(), attenuation.constant);
		program.setUniform((name + "linear").c_str(), attenuation.linear);
		program.setUniform((name + "quadratic").c_str(), attenuation.quadratic);
	}

private:
	glm::vec3 position;
	Attenuation attenuation;
};
