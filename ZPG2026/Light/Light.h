/**
 * @file Light.h
 *
 * @author SKL0067
 **/
#pragma once

#include "../Shader/ShaderProgram.h"
#include <glm/vec3.hpp>
#include <string>

enum class LightType {
	POINT = 0,
	DIRECTIONAL = 1,
	SPOT = 2
};

class Light
{
public:
	Light(const glm::vec3& color = glm::vec3(1.0f), float intensity = 1.0f)
		: color(color), intensity(intensity) {}
	virtual ~Light() = default;

	const glm::vec3& getColor() const { return color; }
	float getIntensity() const { return intensity; }
	glm::vec3 getEmittedColor() const { return color * intensity; }
	bool isEnabled() const { return enabled; }

	void setColor(const glm::vec3& newColor) { color = newColor; }
	void setIntensity(float newIntensity) { intensity = newIntensity; }
	void setEnabled(bool value) { enabled = value; }

	virtual void upload(ShaderProgram& program, const std::string& name) const {
		program.setUniform((name + "color").c_str(), getEmittedColor());
	}

protected:
	glm::vec3 color;
	float intensity;
	bool enabled = true;
};
