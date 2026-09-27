#include "App.h"

App::App()
{
	this->window = nullptr;
	this->shaderProgram = nullptr;
	this->shaderProgram2 = nullptr;
	this->shaderProgram3 = nullptr;
	this->shaderProgram4 = nullptr;
	this->model = nullptr;
	this->model2 = nullptr;
	this->model3 = nullptr;
	this->model4 = nullptr;
}

void App::run()
{
	this->init();

	if (Settings::PrintVersionInfo) {
		this->printVersionInfo();
	}

	this->window->setViewportFromFramebuffer();

	this->prepareShaders();
	
	this->prepareModels();

	glEnable(GL_DEPTH_TEST);
	this->loop();

	this->window->destroyWindow();

	glfwTerminate();
	exit(EXIT_SUCCESS);
}

void App::forceVersion(int major, int minor, bool forwardCompatible, bool isCore)
{
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, major);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, minor);
	glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, forwardCompatible ? GL_TRUE : GL_FALSE);
	glfwWindowHint(GLFW_OPENGL_PROFILE, isCore ? GLFW_OPENGL_CORE_PROFILE : GLFW_OPENGL_COMPAT_PROFILE);
}

void App::printVersionInfo()
{
	printf("OpenGL Version: %s\n", glGetString(GL_VERSION));
	printf("Vendor %s\n", glGetString(GL_VENDOR));
	printf("Renderer %s\n", glGetString(GL_RENDERER));
	printf("GLSL %s\n", glGetString(GL_SHADING_LANGUAGE_VERSION));
	int major, minor, revision;
	glfwGetVersion(&major, &minor, &revision);
	printf("Using GLFW %i.%i.%i\n", major, minor, revision);
	printf("Generated using GLAD version %s\n","2.0.8");
}

void App::init()
{
	this->window = new Window();

	glfwSetErrorCallback(error_callback);
	if (!glfwInit()) {
		fprintf(stderr, "ERROR: could not start GLFW3\n");
		exit(EXIT_FAILURE);
	}

	if (Settings::Version::FORCE_VERSION) {
		this->forceVersion(Settings::Version::MAJOR, Settings::Version::MINOR, Settings::Version::FORWARD_COMPAT, Settings::Version::CORE_PROFILE);
	}

	this->window->createWindow();

	if (!gladLoadGL((GLADloadfunc)glfwGetProcAddress)) {
		fprintf(stderr, "Failed to initialize GLAD\n");
		exit(EXIT_FAILURE);
	}

	if (Settings::BindCallbacks)
	{
		this->window->setCallbacks();
	}
	
}

void App::loop()
{
	while (!this->window->shouldClose()) {
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
		
		this->drawAll();

		glfwPollEvents();

		this->window->swapBuffers();
	}
}

void App::prepareShaders()
{
	this->shaderProgram = new ShaderProgram("shaders/basic_corner1.vert", "shaders/basic.frag");

	this->shaderProgram2 = new ShaderProgram("shaders/basic_corner2.vert", "shaders/basic_red.frag");

	this->shaderProgram3 = new ShaderProgram("shaders/basic_corner3.vert", "shaders/basic_green.frag");

	this->shaderProgram4 = new ShaderProgram("shaders/basic_corner4.vert", "shaders/basic_blue.frag");
}

void App::prepareModels()
{
	this->model = new Model6(suziSmooth, 2904);

	this->model2 = new Model6(triangle, 3);

	this->model3 = new Model6(tree, 92814);

	this->model4 = new Model6(sphere, 2880);
}

void App::drawAll()
{
	this->shaderProgram->use();
	
	this->model->draw();

	this->shaderProgram2->use();

	this->model2->draw();

	this->shaderProgram3->use();

	this->model3->draw();

	this->shaderProgram4->use();

	this->model4->draw();
}

App::~App() {
	delete this->window;
	delete this->shaderProgram;
	delete this->shaderProgram2;
	delete this->shaderProgram3;
	delete this->shaderProgram4;
	delete this->model;
	delete this->model2;
	delete this->model3;
	delete this->model4;
}