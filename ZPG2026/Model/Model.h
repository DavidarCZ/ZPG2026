/**
 * @file Model.h
 *
 * @author SKL0067
 **/
#pragma once

#include <glad/gl.h>
#include <glm/glm.hpp>
#include <cstddef>
#include <vector>

enum class VertexLayout {
	POSITION_NORMAL,
	POSITION_NORMAL_COLOR,
	POSITION_COLOR_NORMAL,
	POSITION_NORMAL_UV
};

class Model
{
public:
	Model(const float* vertices, size_t floatCount, VertexLayout layout);
	~Model();
	void draw() const;
	void setInstanceMatrices(const std::vector<glm::mat4>& matrices);
	void drawInstanced() const;

private:
	int floatsPerVertex(VertexLayout layout) const;
	void enableAttribute(GLuint location, int components, int strideInFloats, int offsetInFloats) const;

	GLuint VBO = 0;
	GLuint VAO = 0;
	GLsizei vertexCount = 0;
	GLuint instanceVBO = 0;
	GLsizei instanceCount = 0;
};
