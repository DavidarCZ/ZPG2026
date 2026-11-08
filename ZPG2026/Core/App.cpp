/**
 * @file App.cpp
 *
 * @author SKL0067
 **/
#include "App.h"

#include <cstdio>
#include <stdexcept>
#include <string>

namespace {
	void errorCallback(int error, const char* description)
	{
		fprintf(stderr, "GLFW error %d: %s\n", error, description);
	}
}

App::App() : controller(this)
{
	glfwSetErrorCallback(errorCallback);
	if (!glfwInit()) {
		throw std::runtime_error("Could not start GLFW.");
	}

	if (Settings::Version::FORCE_VERSION) {
		glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, Settings::Version::MAJOR);
		glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, Settings::Version::MINOR);
		glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, Settings::Version::FORWARD_COMPAT ? GL_TRUE : GL_FALSE);
		glfwWindowHint(GLFW_OPENGL_PROFILE, Settings::Version::CORE_PROFILE ? GLFW_OPENGL_CORE_PROFILE : GLFW_OPENGL_COMPAT_PROFILE);
	}

	this->window = std::make_unique<Window>(Settings::Window::WIDTH, Settings::Window::HEIGHT, Settings::Window::TITLE);

	if (!gladLoadGL(reinterpret_cast<GLADloadfunc>(glfwGetProcAddress))) {
		throw std::runtime_error("Failed to initialize GLAD.");
	}

	if (Settings::PrintVersionInfo) {
		this->printVersionInfo();
	}

	this->controller.attach(this->window->getHandle());
	glEnable(GL_DEPTH_TEST);
	glEnable(GL_TEXTURE_CUBE_MAP_SEAMLESS);

	this->window->getFramebufferSize(this->framebufferWidth, this->framebufferHeight);
	this->applyFramebufferSize();

	this->buildScenes();
	this->setCurrentScene(0);
}

App::~App()
{
	this->currentScene = nullptr;
	this->scenes.clear();
	this->window.reset();
	glfwTerminate();
}

void App::run()
{
	double lastFrameTime = glfwGetTime();
	while (!this->window->shouldClose()) {
		const double currentFrameTime = glfwGetTime();
		const float deltaTime = static_cast<float>(currentFrameTime - lastFrameTime);
		lastFrameTime = currentFrameTime;

		glfwPollEvents();
		this->controller.update(deltaTime);

		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
		if (this->currentScene) {
			this->currentScene->animate(static_cast<float>(currentFrameTime), deltaTime);
			this->currentScene->draw();
		}

		this->window->swapBuffers();
	}
}

void App::printVersionInfo() const
{
	printf("OpenGL Version: %s\n", glGetString(GL_VERSION));
	printf("Vendor %s\n", glGetString(GL_VENDOR));
	printf("Renderer %s\n", glGetString(GL_RENDERER));
	printf("GLSL %s\n", glGetString(GL_SHADING_LANGUAGE_VERSION));
	int major, minor, revision;
	glfwGetVersion(&major, &minor, &revision);
	printf("Using GLFW %i.%i.%i\n", major, minor, revision);
	printf("Texture units: %d\n", Texture::getMaxUnits());
}

void App::buildScenes()
{
	this->scenes = SceneRegistry::createAll();

	printf("\nScenes:\n");
	for (size_t i = 0; i < this->scenes.size(); i++) {
		this->scenes[i]->setCamera(&this->camera);
		this->scenes[i]->build();
		const std::string key = i < 10 ? std::to_string((i + 1) % 10) : "->";
		printf("  [%s] %s\n", key.c_str(), this->scenes[i]->getName().c_str());
	}
	printf("Keys: 1-9, 0 or Left/Right arrows switch scenes | WASD + Space/Shift move | RMB look around | wheel zoom | R resize mode | Esc quit\n\n");
}

void App::setCurrentScene(int index)
{
	if (index < 0 || index >= static_cast<int>(this->scenes.size())) {
		return;
	}

	this->currentSceneIndex = index;
	this->currentScene = this->scenes[index].get();

	const CameraStart& start = this->currentScene->getCameraStart();
	this->camera.reset(start.position, start.yaw, start.pitch);

	const std::string title = std::string(Settings::Window::TITLE) + " - " + std::to_string(index + 1) + ": " + this->currentScene->getName();
	this->window->setTitle(title.c_str());
	printf("Scene %d: %s\n", index + 1, this->currentScene->getName().c_str());
}

void App::switchScene(int step)
{
	const int count = static_cast<int>(this->scenes.size());
	if (count > 0) {
		this->setCurrentScene(((this->currentSceneIndex + step) % count + count) % count);
	}
}

void App::resize(int width, int height)
{
	if (width <= 0 || height <= 0) {
		return;
	}

	this->framebufferWidth = width;
	this->framebufferHeight = height;
	this->applyFramebufferSize();
}

void App::applyFramebufferSize()
{
	if (this->resizeMode != ResizeMode::WRONG_VIEWPORT) {
		glViewport(0, 0, this->framebufferWidth, this->framebufferHeight);
	}
	if (this->resizeMode != ResizeMode::WRONG_PROJECTION) {
		this->camera.updateAspectRatio(static_cast<float>(this->framebufferWidth), static_cast<float>(this->framebufferHeight));
	}
}

void App::cycleResizeMode()
{
	switch (this->resizeMode) {
	case ResizeMode::CORRECT:
		this->resizeMode = ResizeMode::WRONG_PROJECTION;
		printf("Resize mode: WRONG projection (viewport updated, aspect ratio not)\n");
		break;
	case ResizeMode::WRONG_PROJECTION:
		this->resizeMode = ResizeMode::WRONG_VIEWPORT;
		printf("Resize mode: WRONG viewport (aspect ratio updated, viewport not)\n");
		break;
	case ResizeMode::WRONG_VIEWPORT:
		this->resizeMode = ResizeMode::CORRECT;
		printf("Resize mode: CORRECT (viewport and aspect ratio updated)\n");
		this->applyFramebufferSize();
		break;
	}
}

Camera& App::getCamera()
{
	return this->camera;
}
