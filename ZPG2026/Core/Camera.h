/**
 * @file Camera.h
 *
 * @author SKL0067
 **/
#pragma once

#include "../Patterns/Observable.h"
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

enum class CameraChangeType {
	VIEW,
	PROJECTION
};

class Camera : public Observable {
public:
	Camera(const glm::vec3& position = glm::vec3(0.0f), float yaw = Settings::Camera::YAW, float pitch = Settings::Camera::PITCH);

	glm::mat4 getViewMatrix() const;
	glm::mat4 getProjectionMatrix() const;

	void processKeyboard(CameraMovement direction, float deltaTime);
	void processMouseMovement(float xOffset, float yOffset, bool constrainPitch = true);
	void processMouseScroll(float yOffset);
	void updateAspectRatio(float width, float height);
	void reset(const glm::vec3& newPosition, float newYaw = Settings::Camera::YAW, float newPitch = Settings::Camera::PITCH);

	glm::vec3 getPosition() const { return position; }
	glm::vec3 getFront() const { return front; }
	float getFOV() const { return fov; }
	CameraChangeType getLastChangeType() const { return lastChangeType; }

private:
	void updateCameraVectors();
	void changed(CameraChangeType type);

	glm::vec3 position;
	glm::vec3 front = glm::vec3(0.0f, 0.0f, -1.0f);
	glm::vec3 up = glm::vec3(0.0f, 1.0f, 0.0f);
	glm::vec3 right = glm::vec3(1.0f, 0.0f, 0.0f);
	glm::vec3 worldUp = glm::vec3(0.0f, 1.0f, 0.0f);

	float yaw;
	float pitch;
	float fov = Settings::Camera::FOV;
	float aspectRatio = static_cast<float>(Settings::Window::WIDTH) / static_cast<float>(Settings::Window::HEIGHT);
	CameraChangeType lastChangeType = CameraChangeType::VIEW;
};
