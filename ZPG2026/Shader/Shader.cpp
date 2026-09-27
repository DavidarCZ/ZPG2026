#include "Shader.h"

Shader::Shader(ShaderType type, const char* shaderFile) {
	this->type = type;
	this->shaderID = glCreateShader(type == ShaderType::VERTEX ? GL_VERTEX_SHADER : GL_FRAGMENT_SHADER);

	if (this->shaderID == 0)
	{
		std::cout << "Unable to create shader" << std::endl;
		exit(EXIT_FAILURE);
	}

	std::ifstream file(shaderFile);
	if (!file.is_open())
	{
		std::cout << "Unable to open file " << shaderFile << std::endl;
		glDeleteShader(this->shaderID);
		exit(-1);
	}
	std::string shaderCode((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());

	this->shaderSource = shaderCode.c_str();
	glShaderSource(this->shaderID, 1, &this->shaderSource, nullptr);

	glCompileShader(this->shaderID);

	GLint success;
	glGetShaderiv(this->shaderID, GL_COMPILE_STATUS, &success);
	if (!success)
	{
		char infoLog[1024];
		glGetShaderInfoLog(this->shaderID, sizeof(infoLog), nullptr, infoLog);
		std::cout << "Shader failed:\n" << infoLog << std::endl;
		glDeleteShader(this->shaderID);
		exit(1);
	}
}

Shader::~Shader() {
	if (this->shaderID != 0) {
		glDeleteShader(this->shaderID);
	}
}