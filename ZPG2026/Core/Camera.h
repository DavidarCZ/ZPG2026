/**
 * @file Camera.h
 *
 * @author SKL0067
 **/
#pragma once

#include "../Patterns/Subject.h"
#include "../Utils/Constants.h"
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

enum class CameraMovement {
	FORWARD,
	BACKWARD,
	LEFT,
	RIGHT,
	UP,
	DOWN
};

class Camera : public Subject {
public:
	Camera(const glm::vec3& eye = glm::vec3(0.0f), float yaw = Settings::Camera::YAW, float pitch = Settings::Camera::PITCH);

	glm::mat4 getViewMatrix() const;
	glm::mat4 getProjectionMatrix() const;

	void processKeyboard(CameraMovement direction, float deltaTime);
	void processMouseMovement(float xOffset, float yOffset, bool constrainPitch = true);
	void processMouseScroll(float yOffset);
	void updateAspectRatio(float width, float height);
	void reset(const glm::vec3& newEye, float newYaw = Settings::Camera::YAW, float newPitch = Settings::Camera::PITCH);

	glm::vec3 getEye() const { return eye; }
	glm::vec3 getTarget() const { return target; }
	float getFOV() const { return fov; }

private:
	void updateCameraVectors();
	void changed();

	glm::vec3 eye;
	glm::vec3 target = glm::vec3(0.0f, 0.0f, -1.0f);
	glm::vec3 up = glm::vec3(0.0f, 1.0f, 0.0f);
	glm::vec3 right = glm::vec3(1.0f, 0.0f, 0.0f);
	glm::vec3 worldUp = glm::vec3(0.0f, 1.0f, 0.0f);

	float yaw;
	float pitch;
	float fov = Settings::Camera::FOV;
	float aspectRatio = static_cast<float>(Settings::Window::WIDTH) / static_cast<float>(Settings::Window::HEIGHT);
};
