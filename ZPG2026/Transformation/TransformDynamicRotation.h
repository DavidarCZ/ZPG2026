/**
 * @file TransformDynamicRotation.h
 *
 * @author SKL0067
 **/
#pragma once
#include "Transform.h"
#include <GLFW/glfw3.h>

class TransformDynamicRotation : public Transform {
public:
	TransformDynamicRotation(float degreesPerSecond, const glm::vec3& axis, float initialAngleDeg = 0.0f)
		: speed(degreesPerSecond), axis(axis), initialAngle(initialAngleDeg) {
	}
	glm::mat4 getMatrix() const override {
		const float angle = initialAngle + speed * static_cast<float>(glfwGetTime());
		return glm::rotate(glm::mat4(1.0f), glm::radians(angle), axis);
	}

private:
	float speed;
	glm::vec3 axis;
	float initialAngle;
};
