/**
 * @file Model.cpp
 *
 * @author SKL0067
 **/
#include "Model.h"

#include <cstdint>

namespace {
	int floatsPerVertex(VertexLayout layout)
	{
		switch (layout) {
		case VertexLayout::POSITION:			return 3;
		case VertexLayout::POSITION_NORMAL:		return 6;
		case VertexLayout::POSITION_NORMAL_UV:	return 8;
		default:								return 9;
		}
	}

	void enableAttribute(GLuint location, int components, GLsizei stride, int offsetInFloats)
	{
		glEnableVertexAttribArray(location);
		glVertexAttribPointer(location, components, GL_FLOAT, GL_FALSE, stride, reinterpret_cast<void*>(static_cast<std::uintptr_t>(offsetInFloats * sizeof(float))));
	}
}

Model::Model(const float* vertices, int vertexCount, VertexLayout layout)
{
	this->vertexCount = vertexCount;
	const int floats = floatsPerVertex(layout);
	const GLsizei stride = floats * static_cast<GLsizei>(sizeof(float));

	glGenBuffers(1, &this->VBO);
	glBindBuffer(GL_ARRAY_BUFFER, this->VBO);
	glBufferData(GL_ARRAY_BUFFER, static_cast<GLsizeiptr>(vertexCount) * stride, vertices, GL_STATIC_DRAW);

	glGenVertexArrays(1, &this->VAO);
	glBindVertexArray(this->VAO);

	enableAttribute(0, 3, stride, 0);
	switch (layout) {
	case VertexLayout::POSITION:
		break;
	case VertexLayout::POSITION_NORMAL:
		enableAttribute(1, 3, stride, 3);
		break;
	case VertexLayout::POSITION_NORMAL_COLOR:
		enableAttribute(1, 3, stride, 3);
		enableAttribute(2, 3, stride, 6);
		break;
	case VertexLayout::POSITION_COLOR_NORMAL:
		enableAttribute(1, 3, stride, 6);
		enableAttribute(2, 3, stride, 3);
		break;
	case VertexLayout::POSITION_NORMAL_UV:
		enableAttribute(1, 3, stride, 3);
		enableAttribute(3, 2, stride, 6);
		break;
	}

	glBindVertexArray(0);
}

Model::~Model()
{
	glDeleteBuffers(1, &this->VBO);
	glDeleteVertexArrays(1, &this->VAO);
}

void Model::draw() const
{
	glBindVertexArray(this->VAO);
	glDrawArrays(GL_TRIANGLES, 0, this->vertexCount);
	glBindVertexArray(0);
}
