/**
 * @file Controller.h
 *
 * @author SKL0067
 **/
#pragma once

#include <glad/gl.h>
#include <GLFW/glfw3.h>

class App;

class Controller
{
public:
	Controller(App* app);

	void attach(GLFWwindow* window);
	void update(float deltaTime);

private:
	static Controller* from(GLFWwindow* window);
	static void keyCallback(GLFWwindow* window, int key, int scancode, int action, int mods);
	static void cursorPositionCallback(GLFWwindow* window, double x, double y);
	static void mouseButtonCallback(GLFWwindow* window, int button, int action, int mods);
	static void scrollCallback(GLFWwindow* window, double xOffset, double yOffset);
	static void framebufferSizeCallback(GLFWwindow* window, int width, int height);

	void handleKey(GLFWwindow* window, int key, int action);
	void handleCursorPosition(double x, double y);
	void handleMouseButton(GLFWwindow* window, int button, int action);

	App* app;
	bool forwardHeld = false;
	bool backwardHeld = false;
	bool leftHeld = false;
	bool rightHeld = false;
	bool upHeld = false;
	bool downHeld = false;
	bool lookingAround = false;
	bool firstMousePosition = true;
	double lastMouseX = 0.0;
	double lastMouseY = 0.0;
};
