/**
 * @file Window.cpp
 *
 * @author SKL0067
 **/
#include "Window.h"

#include <stdexcept>

Window::Window(int width, int height, const char* title)
{
	this->window = glfwCreateWindow(width, height, title, nullptr, nullptr);
	if (!this->window) {
		throw std::runtime_error("Unable to create the GLFW window.");
	}
	glfwMakeContextCurrent(this->window);
	glfwSwapInterval(1);
}

Window::~Window()
{
	glfwDestroyWindow(this->window);
}

GLFWwindow* Window::getHandle() const
{
	return this->window;
}

bool Window::shouldClose() const
{
	return glfwWindowShouldClose(this->window);
}

void Window::getFramebufferSize(int& outWidth, int& outHeight) const
{
	glfwGetFramebufferSize(this->window, &outWidth, &outHeight);
}

void Window::setTitle(const char* title)
{
	glfwSetWindowTitle(this->window, title);
}

void Window::swapBuffers()
{
	glfwSwapBuffers(this->window);
}
