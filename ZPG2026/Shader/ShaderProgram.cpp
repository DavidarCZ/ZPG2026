#include "ShaderProgram.h"

ShaderProgram::ShaderProgram(Shader* vertexShader, Shader* fragmentShader) {
	this->vertexShader = vertexShader;
	this->fragmentShader = fragmentShader;
	this->shaderProgramID = glCreateProgram();
	glAttachShader(this->shaderProgramID, this->vertexShader->shaderID);
	glAttachShader(this->shaderProgramID, this->fragmentShader->shaderID);
	glLinkProgram(this->shaderProgramID);

	GLint status;
	glGetProgramiv(this->shaderProgramID, GL_LINK_STATUS, &status);
	if (status == GL_FALSE)
	{
		GLint infoLogLength;
		glGetProgramiv(this->shaderProgramID, GL_INFO_LOG_LENGTH, &infoLogLength);
		GLchar* strInfoLog = new GLchar[infoLogLength + 1];
		glGetProgramInfoLog(this->shaderProgramID, infoLogLength, NULL, strInfoLog);
		fprintf(stderr, "Linker failure: %s\n", strInfoLog);
		delete[] strInfoLog;
		exit(EXIT_FAILURE);
	}
	else
	{
		printf("Shader program linked successfully.\n");
	}
}

ShaderProgram::~ShaderProgram() {
	if (this->shaderProgramID != 0) {
		glDeleteProgram(this->shaderProgramID);
	}
	delete this->vertexShader;
	delete this->fragmentShader;
}

void ShaderProgram::use() {
	glUseProgram(this->shaderProgramID);
}

ShaderProgram::ShaderProgram(const char* vertexFile, const char* fragmentFile) {
	this->vertexShader = new Shader();
	this->vertexShader->createShaderFromFile(ShaderType::VERTEX, vertexFile);
	this->fragmentShader = new Shader();
	this->fragmentShader->createShaderFromFile(ShaderType::FRAGMENT, fragmentFile);
	this->shaderProgramID = glCreateProgram();
	glAttachShader(this->shaderProgramID, this->vertexShader->shaderID);
	glAttachShader(this->shaderProgramID, this->fragmentShader->shaderID);
	glLinkProgram(this->shaderProgramID);
	GLint status;
	glGetProgramiv(this->shaderProgramID, GL_LINK_STATUS, &status);
	if (status == GL_FALSE)
	{
		GLint infoLogLength;
		glGetProgramiv(this->shaderProgramID, GL_INFO_LOG_LENGTH, &infoLogLength);
		GLchar* strInfoLog = new GLchar[infoLogLength + 1];
		glGetProgramInfoLog(this->shaderProgramID, infoLogLength, NULL, strInfoLog);
		fprintf(stderr, "Linker failure: %s\n", strInfoLog);
		delete[] strInfoLog;
		exit(EXIT_FAILURE);
	}
	else
	{
		printf("Shader program linked successfully.\n");
	}
}