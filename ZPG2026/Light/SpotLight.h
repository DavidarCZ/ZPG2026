/**
 * @file SpotLight.h
 *
 * @author SKL0067
 **/
#pragma once

#include "PointLight.h"
#include <glm/glm.hpp>

enum class SpotEdge {
	SHARP = 0,
	LINEAR = 1,
	SMOOTH = 2
};

class SpotLight : public PointLight
{
public:
	SpotLight(const glm::vec3& position, const glm::vec3& direction, float cutOffDegrees, float outerCutOffDegrees, const glm::vec3& color = glm::vec3(1.0f), float intensity = 1.0f, const Attenuation& attenuation = Attenuation())
		: PointLight(position, color, intensity, attenuation), direction(glm::normalize(direction)), cutOff(glm::cos(glm::radians(cutOffDegrees))), outerCutOff(glm::cos(glm::radians(outerCutOffDegrees)))
	{}

	const glm::vec3& getDirection() const { return direction; }
	void setDirection(const glm::vec3& newDirection) { direction = glm::normalize(newDirection); }
	SpotEdge getEdge() const { return edge; }
	void setEdge(SpotEdge newEdge) { edge = newEdge; }

	void upload(ShaderProgram& program, const std::string& name) const override {
		PointLight::upload(program, name);
		program.setUniform((name + "type").c_str(), static_cast<int>(LightType::SPOT));
		program.setUniform((name + "direction").c_str(), direction);
		program.setUniform((name + "cutOff").c_str(), cutOff);
		program.setUniform((name + "outerCutOff").c_str(), outerCutOff);
		program.setUniform((name + "edge").c_str(), static_cast<int>(edge));
	}

private:
	glm::vec3 direction;
	float cutOff;
	float outerCutOff;
	SpotEdge edge = SpotEdge::LINEAR;
};
