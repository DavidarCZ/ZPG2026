/**
 * @file Model.cpp
 *
 * @author SKL0067
 **/
#include "Model.h"

Model::Model(const float* vertices, size_t floatCount, VertexLayout layout)
{
	const int floats = this->floatsPerVertex(layout);
	this->vertexCount = static_cast<GLsizei>(floatCount / floats);

	glGenBuffers(1, &this->VBO);
	glBindBuffer(GL_ARRAY_BUFFER, this->VBO);
	glBufferData(GL_ARRAY_BUFFER, floatCount * sizeof(float), vertices, GL_STATIC_DRAW);

	glGenVertexArrays(1, &this->VAO);
	glBindVertexArray(this->VAO);

	this->enableAttribute(0, 3, floats, 0);
	switch (layout) {
	case VertexLayout::POSITION_NORMAL:
		this->enableAttribute(1, 3, floats, 3);
		break;
	case VertexLayout::POSITION_NORMAL_COLOR:
		this->enableAttribute(1, 3, floats, 3);
		this->enableAttribute(2, 3, floats, 6);
		break;
	case VertexLayout::POSITION_COLOR_NORMAL:
		this->enableAttribute(1, 3, floats, 6);
		this->enableAttribute(2, 3, floats, 3);
		break;
	case VertexLayout::POSITION_NORMAL_UV:
		this->enableAttribute(1, 3, floats, 3);
		this->enableAttribute(3, 2, floats, 6);
		break;
	}

	glBindVertexArray(0);
}

Model::~Model()
{
	glDeleteBuffers(1, &this->VBO);
	glDeleteBuffers(1, &this->instanceVBO);
	glDeleteVertexArrays(1, &this->VAO);
}

int Model::floatsPerVertex(VertexLayout layout) const
{
	switch (layout) {
	case VertexLayout::POSITION_NORMAL:
		return 6;
	case VertexLayout::POSITION_NORMAL_UV:
		return 8;
	case VertexLayout::POSITION_NORMAL_COLOR:
	case VertexLayout::POSITION_COLOR_NORMAL:
		return 9;
	}
	return 0;
}

void Model::enableAttribute(GLuint location, int components, int strideInFloats, int offsetInFloats) const
{
	glEnableVertexAttribArray(location);
	glVertexAttribPointer(location, components, GL_FLOAT, GL_FALSE, strideInFloats * sizeof(float), (GLvoid*)(offsetInFloats * sizeof(float)));
}

void Model::draw() const
{
	glBindVertexArray(this->VAO);
	glDrawArrays(GL_TRIANGLES, 0, this->vertexCount);
	glBindVertexArray(0);
}

void Model::setInstanceMatrices(const std::vector<glm::mat4>& matrices)
{
	this->instanceCount = static_cast<GLsizei>(matrices.size());

	glGenBuffers(1, &this->instanceVBO);
	glBindBuffer(GL_ARRAY_BUFFER, this->instanceVBO);
	glBufferData(GL_ARRAY_BUFFER, matrices.size() * sizeof(glm::mat4), matrices.data(), GL_STATIC_DRAW);

	glBindVertexArray(this->VAO);
	for (GLuint column = 0; column < 4; column++) {
		const GLuint location = 4 + column;
		glEnableVertexAttribArray(location);
		glVertexAttribPointer(location, 4, GL_FLOAT, GL_FALSE, sizeof(glm::mat4), (GLvoid*)(column * sizeof(glm::vec4)));
		glVertexAttribDivisor(location, 1);
	}
	glBindVertexArray(0);
}

void Model::drawInstanced() const
{
	glBindVertexArray(this->VAO);
	glDrawArraysInstanced(GL_TRIANGLES, 0, this->vertexCount, this->instanceCount);
	glBindVertexArray(0);
}
