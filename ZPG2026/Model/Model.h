/**
 * @file Model.h
 *
 * @author SKL0067
 **/
#pragma once

#include <glad/gl.h>

// Shader locations: 0 = position, 1 = normal, 2 = color, 3 = uv
enum class VertexLayout {
	POSITION,
	POSITION_NORMAL,
	POSITION_NORMAL_COLOR,
	POSITION_COLOR_NORMAL,
	POSITION_NORMAL_UV
};

class Model
{
public:
	Model(const float* vertices, int vertexCount, VertexLayout layout);
	~Model();
	void draw() const;

private:
	GLuint VBO = 0;
	GLuint VAO = 0;
	GLsizei vertexCount = 0;
};
