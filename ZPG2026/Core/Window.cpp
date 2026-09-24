#include "Window.h"

Window::Window()
{
	window = nullptr;
	this->width = 0;
	this->height = 0;
}

void Window::createWindow()
{
	this->window = glfwCreateWindow(Settings::Window::WIDTH, Settings::Window::HEIGHT, Settings::Window::TITLE, NULL, NULL);
	if (!this->window) {
		glfwTerminate();
		exit(EXIT_FAILURE);
	}
	glfwMakeContextCurrent(this->window);
	glfwSwapInterval(1);
}

void Window::setCallbacks()
{
	glfwSetKeyCallback(this->window, key_callback);
	glfwSetCursorPosCallback(this->window, cursor_callback);
	glfwSetMouseButtonCallback(this->window, button_callback);
	glfwSetWindowFocusCallback(this->window, window_focus_callback);
	glfwSetWindowIconifyCallback(this->window, window_iconify_callback);
	glfwSetWindowSizeCallback(this->window, window_size_callback);
}

bool Window::shouldClose()
{
	return glfwWindowShouldClose(this->window);
}

void Window::setViewportFromFramebuffer()
{
	glfwGetFramebufferSize(this->window, &this->width, &this->height);
	glViewport(0, 0, this->width, this->height);
	printf("Framebuffer size: %d x %d\n", this->width, this->height);
}

void Window::swapBuffers()
{
	glfwSwapBuffers(this->window);
}

void Window::destroyWindow()
{
	glfwDestroyWindow(this->window);
}

Window::~Window()
{
	if (this->window != nullptr) {
		glfwDestroyWindow(this->window);
	}
}