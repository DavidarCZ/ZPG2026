#include "Shader.h"

Shader::Shader(ShaderType type, const char* shaderSource) {
	this->type = type;
	this->shaderSource = shaderSource;
	this->shaderID = glCreateShader(this->type == ShaderType::VERTEX ? GL_VERTEX_SHADER : GL_FRAGMENT_SHADER);
	glShaderSource(this->shaderID, 1, &this->shaderSource, NULL);
	glCompileShader(this->shaderID);
}

Shader::~Shader() {
	if (this->shaderID != 0) {
		glDeleteShader(this->shaderID);
	}
}



