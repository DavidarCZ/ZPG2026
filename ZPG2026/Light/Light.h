/**
 * @file Light.h
 *
 * @author SKL0067
 **/
#pragma once

#include <glm/vec3.hpp>

class Light
{
public:
	Light(const glm::vec3& color = glm::vec3(1.0f), float intensity = 1.0f)
		: color(color), intensity(intensity) {}
	virtual ~Light() = default;

	const glm::vec3& getColor() const { return color; }
	float getIntensity() const { return intensity; }
	glm::vec3 getEmittedColor() const { return color * intensity; }

	void setColor(const glm::vec3& newColor) { color = newColor; }
	void setIntensity(float newIntensity) { intensity = newIntensity; }

protected:
	glm::vec3 color;
	float intensity;
};
