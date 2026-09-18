#include "App.h"

App::App()
{
	this->window = new Window();
}

void App::run()
{
	this->init();

	// Sets the key callback
	this->window->setCallbacks();

	// Get version info
	this->printVersionInfo();

	this->window->setViewportFromFramebuffer();

	//create and compile shaders
	Shader* vertexShader = new Shader(ShaderType::VERTEX, basic_vertex);
	Shader* fragmentShader = new Shader(ShaderType::FRAGMENT, yellow_fragment);
	shaderProgram = new ShaderProgram(vertexShader, fragmentShader);

	// Vertex Buffer Object ( VBO)
	GLuint VBO = 0;
	glGenBuffers(1, &VBO); // generate the VBO
	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(rectangle),
		rectangle, GL_STATIC_DRAW);
	// Vertex Array Object ( VAO)
	GLuint VAO = 0;
	glGenVertexArrays(1, &VAO); // generate the VAO
	glBindVertexArray(VAO); // bind the VAO
	glEnableVertexAttribArray(0); // enable vertex attributes
	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 0, NULL);

	while (!this->window->shouldClose()) {
		// clear color and depth buffer
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
		this->shaderProgram->use();
		glBindVertexArray(VAO);
		// draw rectangle using two triangles
		glDrawArrays(GL_TRIANGLES, 0, 6); //mode,first,count
		// update other events like input handling
		glfwPollEvents();
		// put the stuff we’ve been drawing onto the display
		this->window->swapBuffers();
	}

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
	printf("Using GLEW %s\n", glewGetString(GLEW_VERSION));
	printf("Vendor %s\n", glGetString(GL_VENDOR));
	printf("Renderer %s\n", glGetString(GL_RENDERER));
	printf("GLSL %s\n", glGetString(GL_SHADING_LANGUAGE_VERSION));
	int major, minor, revision;
	glfwGetVersion(&major, &minor, &revision);
	printf("Using GLFW %i.%i.%i\n", major, minor, revision);
}

void App::init()
{
	glfwSetErrorCallback(error_callback);
	if (!glfwInit()) {
		fprintf(stderr, "ERROR: could not start GLFW3\n");
		exit(EXIT_FAILURE);
	}

	//initialize concrete version
	//this->forceVersion(3, 3, true, true);

	this->window->createWindow();

	// start GLEW extension handler
	glewExperimental = GL_TRUE;
	if (glewInit() != GLEW_OK) {
		fprintf(stderr, "ERROR: could not start GLEW\n");
		exit(EXIT_FAILURE);
	}
}

void App::loop()
{
	// Main loop
}

App::~App() {
	delete this->window;
	delete this->shaderProgram;
}