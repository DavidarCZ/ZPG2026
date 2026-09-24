#include "App.h"

App::App()
{
	this->window = nullptr;
	this->shaderProgram = nullptr;
	this->shaderProgram2 = nullptr;
	this->rectangleModel = nullptr;
	this->triangleModel = nullptr;
}

void App::run()
{
	this->init();

	if (Settings::PrintVersionInfo) {
		this->printVersionInfo();
	}

	this->window->setViewportFromFramebuffer();

	this->shaderProgram = new ShaderProgram("shaders/basic.vert", "shaders/basic.frag");

	this->shaderProgram2 = new ShaderProgram("shaders/basic.vert", "shaders/basic.frag");

	this->rectangleModel = new RectangleModel();
	this->triangleModel = new TriangleModel();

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

	// Sets the key callback
	this->window->setCallbacks();
}

void App::loop()
{
	while (!this->window->shouldClose()) {
		// clear color and depth buffer
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
		this->shaderProgram->use();

		this->rectangleModel->draw();

		this->shaderProgram2->use();

		this->triangleModel->draw();
		// update other events like input handling
		glfwPollEvents();
		// put the stuff we’ve been drawing onto the display

		this->window->swapBuffers();
	}
}

App::~App() {
	delete this->window;
	delete this->shaderProgram;
	delete this->shaderProgram2;
	delete this->rectangleModel;
	delete this->triangleModel;
}