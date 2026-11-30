/**
 * @file Controller.cpp
 *
 * @author SKL0067
 **/
#include "Controller.h"

#include "App.h"
#include "Camera.h"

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
	if (this->forwardHeld) camera.processKeyboard(CameraMovement::FORWARD, deltaTime);
	if (this->backwardHeld) camera.processKeyboard(CameraMovement::BACKWARD, deltaTime);
	if (this->leftHeld) camera.processKeyboard(CameraMovement::LEFT, deltaTime);
	if (this->rightHeld) camera.processKeyboard(CameraMovement::RIGHT, deltaTime);
	if (this->upHeld) camera.processKeyboard(CameraMovement::UP, deltaTime);
	if (this->downHeld) camera.processKeyboard(CameraMovement::DOWN, deltaTime);
}

void Controller::handleKey(GLFWwindow* window, int key, int action)
{
	const bool held = action != GLFW_RELEASE;
	switch (key) {
	case GLFW_KEY_W: this->forwardHeld = held; return;
	case GLFW_KEY_S: this->backwardHeld = held; return;
	case GLFW_KEY_A: this->leftHeld = held; return;
	case GLFW_KEY_D: this->rightHeld = held; return;
	case GLFW_KEY_SPACE: this->upHeld = held; return;
	case GLFW_KEY_LEFT_SHIFT: this->downHeld = held; return;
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
	case GLFW_KEY_M:
		this->app->cycleClickMode();
		break;
	case GLFW_KEY_F:
		this->app->toggleFlashlight();
		break;
	case GLFW_KEY_G:
		this->app->cycleFlashlightEdge();
		break;
	case GLFW_KEY_0:
		this->app->setCurrentScene(9);
		break;
	default:
		if (key >= GLFW_KEY_1 && key <= GLFW_KEY_9) {
			this->app->setCurrentScene(key - GLFW_KEY_1);
		}
		else {
			this->app->sceneKey(key);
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

void Controller::handleMouseButton(GLFWwindow* window, int button, int action)
{
	if (button == GLFW_MOUSE_BUTTON_LEFT && action == GLFW_PRESS) {
		double x, y;
		glfwGetCursorPos(window, &x, &y);
		this->app->requestClick(x, y);
		return;
	}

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
	from(window)->handleMouseButton(window, button, action);
}

void Controller::scrollCallback(GLFWwindow* window, double xOffset, double yOffset)
{
	from(window)->app->getCamera().processMouseScroll(static_cast<float>(yOffset));
}

void Controller::framebufferSizeCallback(GLFWwindow* window, int width, int height)
{
	from(window)->app->resize(width, height);
}
