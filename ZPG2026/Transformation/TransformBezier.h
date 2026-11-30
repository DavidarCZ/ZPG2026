/**
 * @file TransformBezier.h
 *
 * @author SKL0067
 **/
#pragma once
#include "Transform.h"
#include "BezierSpline.h"
#include <GLFW/glfw3.h>
#include <cmath>

class TransformBezier : public Transform {
public:
	TransformBezier(const BezierSpline* spline, float secondsPerTrip, bool orientByTangent = true, float startOffsetSeconds = 0.0f)
		: spline(spline), secondsPerTrip(secondsPerTrip), orientByTangent(orientByTangent), startTime(glfwGetTime() - startOffsetSeconds) {
	}
	glm::mat4 getMatrix() const override {
		const float elapsed = static_cast<float>(glfwGetTime() - startTime);
		bool forward = true;
		float t;
		if (spline->isClosed()) {
			t = std::fmod(elapsed / secondsPerTrip, 1.0f);
		}
		else {
			const float phase = std::fmod(elapsed / secondsPerTrip, 2.0f);
			forward = phase <= 1.0f;
			t = forward ? phase : 2.0f - phase;
		}

		const glm::vec3 position = spline->point(t);
		glm::mat4 matrix = glm::translate(glm::mat4(1.0f), position);
		if (!orientByTangent) {
			return matrix;
		}

		glm::vec3 direction = spline->tangent(t);
		if (!forward) {
			direction = -direction;
		}
		const float yaw = std::atan2(-direction.z, direction.x);
		const float pitch = std::atan2(direction.y, glm::length(glm::vec2(direction.x, direction.z)));
		matrix = glm::rotate(matrix, yaw, glm::vec3(0.0f, 1.0f, 0.0f));
		matrix = glm::rotate(matrix, pitch, glm::vec3(0.0f, 0.0f, 1.0f));
		return matrix;
	}

private:
	const BezierSpline* spline;
	float secondsPerTrip;
	bool orientByTangent;
	double startTime;
};
