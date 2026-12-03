/**
 * @file Camera.cpp
 *
 * @author SKL0067
 **/
#include "Camera.h"

Camera::Camera(const glm::vec3& eye, float yaw, float pitch)
	: eye(eye), yaw(yaw), pitch(pitch)
{
	updateCameraVectors();
}

glm::mat4 Camera::getViewMatrix() const
{
	return glm::lookAt(eye, eye + target, up);
}

glm::mat4 Camera::getProjectionMatrix() const
{
	return glm::perspective(glm::radians(fov), aspectRatio, Settings::Camera::NEAR_PLANE, Settings::Camera::FAR_PLANE);
}

void Camera::processKeyboard(CameraMovement direction, float deltaTime)
{
	const float velocity = Settings::Camera::SPEED * deltaTime;

	switch (direction) {
	case CameraMovement::FORWARD:	eye += target * velocity; break;
	case CameraMovement::BACKWARD:	eye -= target * velocity; break;
	case CameraMovement::LEFT:		eye -= right * velocity; break;
	case CameraMovement::RIGHT:		eye += right * velocity; break;
	case CameraMovement::UP:		eye += up * velocity; break;
	case CameraMovement::DOWN:		eye -= up * velocity; break;
	}

	changed();
}

void Camera::processMouseMovement(float xOffset, float yOffset, bool constrainPitch)
{
	yaw += xOffset * Settings::Camera::SENSITIVITY;
	pitch += yOffset * Settings::Camera::SENSITIVITY;

	if (constrainPitch) {
		pitch = glm::clamp(pitch, -89.0f, 89.0f);
	}

	updateCameraVectors();
	changed();
}

void Camera::processMouseScroll(float yOffset)
{
	fov = glm::clamp(fov - yOffset, 1.0f, Settings::Camera::FOV);
	changed();
}

void Camera::updateAspectRatio(float width, float height)
{
	if (width <= 0.0f || height <= 0.0f) {
		return;
	}

	aspectRatio = width / height;
	changed();
}

void Camera::reset(const glm::vec3& newEye, float newYaw, float newPitch)
{
	eye = newEye;
	yaw = newYaw;
	pitch = newPitch;
	fov = Settings::Camera::FOV;
	updateCameraVectors();
	changed();
}

void Camera::updateCameraVectors()
{
	glm::vec3 newTarget;
	newTarget.x = cos(glm::radians(yaw)) * cos(glm::radians(pitch));
	newTarget.y = sin(glm::radians(pitch));
	newTarget.z = sin(glm::radians(yaw)) * cos(glm::radians(pitch));
	target = glm::normalize(newTarget);
	right = glm::normalize(glm::cross(target, worldUp));
	up = glm::normalize(glm::cross(right, target));
}

void Camera::changed()
{
	notifyAll();
}
