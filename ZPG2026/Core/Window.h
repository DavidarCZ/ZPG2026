/**
 * @file Window.h
 *
 * @author SKL0067
 **/
#pragma once

#include <glad/gl.h>
#include <GLFW/glfw3.h>

class Window
{
	public:
		Window(int width, int height, const char* title);
		~Window();
		GLFWwindow* getHandle() const;
		bool shouldClose() const;
		void getFramebufferSize(int& outWidth, int& outHeight) const;
		void getSize(int& outWidth, int& outHeight) const;
		void setTitle(const char* title);
		void swapBuffers();
	private:
		GLFWwindow* window = nullptr;
};
