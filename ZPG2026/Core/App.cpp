/**
 * @file App.cpp
 *
 * @author SKL0067
 **/
#include "App.h"

#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>
#include <cstdio>
#include <cstdlib>
#include <stdexcept>
#include <string>

void App::errorCallback(int error, const char* description)
{
	fprintf(stderr, "GLFW error %d: %s\n", error, description);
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

	this->window = new Window(Settings::Window::WIDTH, Settings::Window::HEIGHT, Settings::Window::TITLE);

	if (!gladLoadGL((GLADloadfunc)glfwGetProcAddress)) {
		throw std::runtime_error("Failed to initialize GLAD.");
	}

	if (Settings::PrintVersionInfo) {
		this->printVersionInfo();
	}

	this->controller.attach(this->window->getHandle());

	ImGui::CreateContext();
	ImGui_ImplGlfw_InitForOpenGL(this->window->getHandle(), true);
	ImGui_ImplOpenGL3_Init("#version 330");

	glEnable(GL_DEPTH_TEST);
	glEnable(GL_TEXTURE_CUBE_MAP_SEAMLESS);
	glEnable(GL_STENCIL_TEST);
	glStencilOp(GL_KEEP, GL_KEEP, GL_REPLACE);

	this->window->getFramebufferSize(this->framebufferWidth, this->framebufferHeight);
	this->applyFramebufferSize();

	this->buildScenes();
	this->setCurrentScene(0);
}

App::~App()
{
	this->currentScene = nullptr;
	for (Scene* scene : this->scenes) {
		delete scene;
	}
	this->scenes.clear();
	ImGui_ImplOpenGL3_Shutdown();
	ImGui_ImplGlfw_Shutdown();
	ImGui::DestroyContext();
	delete this->window;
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

		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);
		if (this->currentScene) {
			this->currentScene->animate(static_cast<float>(currentFrameTime), deltaTime);
			this->currentScene->draw();
		}

		if (this->clickPending) {
			this->clickPending = false;
			this->processClick();
		}

		ImGui_ImplOpenGL3_NewFrame();
		ImGui_ImplGlfw_NewFrame();
		ImGui::NewFrame();
		if (this->currentScene) {
			this->currentScene->drawGui();
		}
		ImGui::Render();
		ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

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
	this->scenes.push_back(new TriangleScene());
	this->scenes.push_back(new BallScene());
	this->scenes.push_back(new LoginScene());
	this->scenes.push_back(new ForestScene());
	this->scenes.push_back(new SolarSystemScene());
	this->scenes.push_back(new LightingModelsScene());
	this->scenes.push_back(new NormalsScene());
	this->scenes.push_back(new SpecularScene());
	this->scenes.push_back(new NightForestScene());
	this->scenes.push_back(new ClassroomScene());
	this->scenes.push_back(new TextureScene());
	this->scenes.push_back(new TrackScene());

	std::srand(2026);

	printf("\nScenes:\n");
	for (int i = 0; i < static_cast<int>(this->scenes.size()); i++) {
		this->scenes[i]->setCamera(&this->camera);
		this->scenes[i]->build();
		printf("  %2d: %s\n", i + 1, this->scenes[i]->getName().c_str());
	}
	printf("Keys: 1-9 (scene 10 = key 0) or Left/Right arrows switch scenes | WASD + Space/Shift move | RMB look around | wheel zoom | R resize mode | LMB click | M click mode | F flashlight | G flashlight edge | Esc quit\n\n");
}

void App::setCurrentScene(int index)
{
	if (index < 0 || index >= static_cast<int>(this->scenes.size())) {
		return;
	}

	this->currentSceneIndex = index;
	this->currentScene = this->scenes[index];

	const CameraStart& start = this->currentScene->getCameraStart();
	this->camera.reset(start.position, start.yaw, start.pitch);

	this->updateTitle();
	printf("Scene %d: %s\n", index + 1, this->currentScene->getName().c_str());
}

void App::updateTitle()
{
	std::string mode;
	switch (this->clickMode) {
	case ClickMode::SELECT: mode = "select"; break;
	case ClickMode::PLACE: mode = "place"; break;
	case ClickMode::PATH: mode = "path"; break;
	}

	const std::string title = std::string(Settings::Window::TITLE) + " - " + std::to_string(this->currentSceneIndex + 1) + ": "
		+ this->currentScene->getName() + " [click: " + mode + "]";
	this->window->setTitle(title.c_str());
}

void App::cycleClickMode()
{
	switch (this->clickMode) {
	case ClickMode::SELECT:
		this->clickMode = ClickMode::PLACE;
		printf("Click mode: PLACE (left click on the ground plants a tree)\n");
		break;
	case ClickMode::PLACE:
		this->clickMode = ClickMode::PATH;
		printf("Click mode: PATH (two left clicks on the ground make a model move between them)\n");
		break;
	case ClickMode::PATH:
		this->clickMode = ClickMode::SELECT;
		printf("Click mode: SELECT (left click identifies an object)\n");
		break;
	}
	this->updateTitle();
}

void App::toggleFlashlight()
{
	if (this->currentScene) {
		this->currentScene->toggleFlashlight();
	}
}

void App::cycleFlashlightEdge()
{
	if (this->currentScene) {
		this->currentScene->cycleFlashlightEdge();
	}
}

void App::sceneKey(int key)
{
	if (this->currentScene) {
		this->currentScene->onKey(key);
	}
}

void App::requestClick(double x, double y)
{
	this->clickX = x;
	this->clickY = y;
	this->clickPending = true;
}

void App::processClick()
{
	int windowWidth, windowHeight;
	this->window->getSize(windowWidth, windowHeight);
	if (windowWidth <= 0 || windowHeight <= 0 || !this->currentScene) {
		return;
	}

	const GLint x = static_cast<GLint>(this->clickX * this->framebufferWidth / windowWidth);
	const GLint y = static_cast<GLint>(this->clickY * this->framebufferHeight / windowHeight);
	const GLint newY = this->framebufferHeight - 1 - y;

	GLubyte color[4];
	GLfloat depth;
	GLuint index;
	glReadPixels(x, newY, 1, 1, GL_RGBA, GL_UNSIGNED_BYTE, color);
	glReadPixels(x, newY, 1, 1, GL_DEPTH_COMPONENT, GL_FLOAT, &depth);
	glReadPixels(x, newY, 1, 1, GL_STENCIL_INDEX, GL_UNSIGNED_INT, &index);

	printf("Clicked on pixel %d, %d, color %02x%02x%02x%02x, depth %f, stencil index %u\n",
		x, y, color[0], color[1], color[2], color[3], depth, index);

	const glm::vec3 screenPoint(static_cast<float>(x), static_cast<float>(newY), depth);
	const glm::vec4 viewport(0.0f, 0.0f, static_cast<float>(this->framebufferWidth), static_cast<float>(this->framebufferHeight));
	const glm::vec3 worldPosition = glm::unProject(screenPoint, this->camera.getViewMatrix(), this->camera.getProjectionMatrix(), viewport);

	printf("unProject [%f, %f, %f]\n", worldPosition.x, worldPosition.y, worldPosition.z);

	this->currentScene->onClick(this->clickMode, static_cast<int>(index), worldPosition);
}

void App::switchScene(int step)
{
	const int count = static_cast<int>(this->scenes.size());
	int index = this->currentSceneIndex + step;
	if (index < 0) {
		index = count - 1;
	}
	if (index >= count) {
		index = 0;
	}
	this->setCurrentScene(index);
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
