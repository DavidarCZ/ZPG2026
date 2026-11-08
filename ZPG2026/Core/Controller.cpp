/**
 * @file Controller.cpp
 *
 * @author SKL0067
 **/
#include "Controller.h"

#include "App.h"
#include "Camera.h"

namespace {
	struct MovementKey
	{
		int key;
		CameraMovement movement;
	};

	const MovementKey MOVEMENT_KEYS[] = {
		{ GLFW_KEY_W, CameraMovement::FORWARD },
		{ GLFW_KEY_S, CameraMovement::BACKWARD },
		{ GLFW_KEY_A, CameraMovement::LEFT },
		{ GLFW_KEY_D, CameraMovement::RIGHT },
		{ GLFW_KEY_SPACE, CameraMovement::UP },
		{ GLFW_KEY_LEFT_SHIFT, CameraMovement::DOWN }
	};

	int keyToSceneIndex(int key)
	{
		if (key == GLFW_KEY_0) {
			return 9;
		}
		if (key >= GLFW_KEY_1 && key <= GLFW_KEY_9) {
			return key - GLFW_KEY_1;
		}
		return -1;
	}
}

Controller::Controller(App* app) : app(app)
{
}

void Controller::attach(GLFWwindow* window)
{
	glfwSetWindowUserPointer(window, this);
	glfwSetKeyCallback(window, keyCallback);
	glfwSetCursorPosCallback(window, cursorPositionCallback);
	glfwSetMouseButtonCallback(window, mouseButtonCallback);
	glfwSetScrollCallback(window, scrollCallback);
	glfwSetFramebufferSizeCallback(window, framebufferSizeCallback);
}

void Controller::update(float deltaTime)
{
	Camera& camera = this->app->getCamera();
	for (const MovementKey& binding : MOVEMENT_KEYS) {
		if (this->movementHeld[static_cast<size_t>(binding.movement)]) {
			camera.processKeyboard(binding.movement, deltaTime);
		}
	}
}

void Controller::handleKey(GLFWwindow* window, int key, int action)
{
	for (const MovementKey& binding : MOVEMENT_KEYS) {
		if (binding.key == key) {
			this->movementHeld[static_cast<size_t>(binding.movement)] = action != GLFW_RELEASE;
			return;
		}
	}

	if (action != GLFW_PRESS) {
		return;
	}

	switch (key) {
	case GLFW_KEY_ESCAPE:
		glfwSetWindowShouldClose(window, GLFW_TRUE);
		break;
	case GLFW_KEY_RIGHT:
		this->app->switchScene(1);
		break;
	case GLFW_KEY_LEFT:
		this->app->switchScene(-1);
		break;
	case GLFW_KEY_R:
		this->app->cycleResizeMode();
		break;
	default:
		if (keyToSceneIndex(key) >= 0) {
			this->app->setCurrentScene(keyToSceneIndex(key));
		}
		break;
	}
}

void Controller::handleCursorPosition(double x, double y)
{
	if (!this->lookingAround) {
		return;
	}

	if (this->firstMousePosition) {
		this->lastMouseX = x;
		this->lastMouseY = y;
		this->firstMousePosition = false;
		return;
	}

	const float xOffset = static_cast<float>(x - this->lastMouseX);
	const float yOffset = static_cast<float>(this->lastMouseY - y);
	this->lastMouseX = x;
	this->lastMouseY = y;
	this->app->getCamera().processMouseMovement(xOffset, yOffset);
}

void Controller::handleMouseButton(int button, int action)
{
	if (button != GLFW_MOUSE_BUTTON_RIGHT) {
		return;
	}

	this->lookingAround = action == GLFW_PRESS;
	this->firstMousePosition = true;
}

Controller* Controller::from(GLFWwindow* window)
{
	return static_cast<Controller*>(glfwGetWindowUserPointer(window));
}

void Controller::keyCallback(GLFWwindow* window, int key, int scancode, int action, int mods)
{
	from(window)->handleKey(window, key, action);
}

void Controller::cursorPositionCallback(GLFWwindow* window, double x, double y)
{
	from(window)->handleCursorPosition(x, y);
}

void Controller::mouseButtonCallback(GLFWwindow* window, int button, int action, int mods)
{
	from(window)->handleMouseButton(button, action);
}

void Controller::scrollCallback(GLFWwindow* window, double xOffset, double yOffset)
{
	from(window)->app->getCamera().processMouseScroll(static_cast<float>(yOffset));
}

void Controller::framebufferSizeCallback(GLFWwindow* window, int width, int height)
{
	from(window)->app->resize(width, height);
}
