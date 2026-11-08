/**
 * @file Camera.cpp
 *
 * @author SKL0067
 **/
#include "Camera.h"

Camera::Camera(const glm::vec3& position, float yaw, float pitch)
	: position(position), yaw(yaw), pitch(pitch)
{
	updateCameraVectors();
}

glm::mat4 Camera::getViewMatrix() const
{
	return glm::lookAt(position, position + front, up);
}

glm::mat4 Camera::getProjectionMatrix() const
{
	return glm::perspective(glm::radians(fov), aspectRatio, Settings::Camera::NEAR_PLANE, Settings::Camera::FAR_PLANE);
}

void Camera::processKeyboard(CameraMovement direction, float deltaTime)
{
	const float velocity = Settings::Camera::SPEED * deltaTime;

	switch (direction) {
	case CameraMovement::FORWARD:	position += front * velocity; break;
	case CameraMovement::BACKWARD:	position -= front * velocity; break;
	case CameraMovement::LEFT:		position -= right * velocity; break;
	case CameraMovement::RIGHT:		position += right * velocity; break;
	case CameraMovement::UP:		position += up * velocity; break;
	case CameraMovement::DOWN:		position -= up * velocity; break;
	}

	changed(CameraChangeType::VIEW);
}

void Camera::processMouseMovement(float xOffset, float yOffset, bool constrainPitch)
{
	yaw += xOffset * Settings::Camera::SENSITIVITY;
	pitch += yOffset * Settings::Camera::SENSITIVITY;

	if (constrainPitch) {
		pitch = glm::clamp(pitch, -89.0f, 89.0f);
	}

	updateCameraVectors();
	changed(CameraChangeType::VIEW);
}

void Camera::processMouseScroll(float yOffset)
{
	fov = glm::clamp(fov - yOffset, 1.0f, Settings::Camera::FOV);
	changed(CameraChangeType::PROJECTION);
}

void Camera::updateAspectRatio(float width, float height)
{
	if (width <= 0.0f || height <= 0.0f) {
		return;
	}

	aspectRatio = width / height;
	changed(CameraChangeType::PROJECTION);
}

void Camera::reset(const glm::vec3& newPosition, float newYaw, float newPitch)
{
	position = newPosition;
	yaw = newYaw;
	pitch = newPitch;
	fov = Settings::Camera::FOV;
	updateCameraVectors();
	changed(CameraChangeType::PROJECTION);
	changed(CameraChangeType::VIEW);
}

void Camera::updateCameraVectors()
{
	glm::vec3 newFront;
	newFront.x = cos(glm::radians(yaw)) * cos(glm::radians(pitch));
	newFront.y = sin(glm::radians(pitch));
	newFront.z = sin(glm::radians(yaw)) * cos(glm::radians(pitch));
	front = glm::normalize(newFront);
	right = glm::normalize(glm::cross(front, worldUp));
	up = glm::normalize(glm::cross(right, front));
}

void Camera::changed(CameraChangeType type)
{
	lastChangeType = type;
	notify();
}
