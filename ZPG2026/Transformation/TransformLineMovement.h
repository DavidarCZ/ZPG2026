/**
 * @file TransformLineMovement.h
 *
 * @author SKL0067
 **/
#pragma once
#include "Transform.h"
#include <GLFW/glfw3.h>
#include <cmath>

class TransformLineMovement : public Transform {
public:
	TransformLineMovement(const glm::vec3& start, const glm::vec3& end, float secondsPerTrip)
		: start(start), end(end), secondsPerTrip(secondsPerTrip), startTime(glfwGetTime()) {
	}
	glm::mat4 getMatrix() const override {
		const float elapsed = static_cast<float>(glfwGetTime() - startTime);
		const float phase = std::fmod(elapsed / secondsPerTrip, 2.0f);
		const float t = phase <= 1.0f ? phase : 2.0f - phase;
		const glm::vec3 position = start + t * (end - start);
		return glm::translate(glm::mat4(1.0f), position);
	}

private:
	glm::vec3 start;
	glm::vec3 end;
	float secondsPerTrip;
	double startTime;
};
