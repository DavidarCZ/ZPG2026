/**
 * @file Texture.cpp
 *
 * @author SKL0067
 **/
#include "Texture.h"

#include <stb_image.h>
#include <stdexcept>

int Texture::unitCounter = 0;

Texture::Texture()
{
}

Texture::Texture(const std::string& file)
{
	this->target = GL_TEXTURE_2D;
	this->takeNextUnit();

	int width = 0;
	int height = 0;
	unsigned char* data = this->loadImage(file, true, width, height);

	glActiveTexture(GL_TEXTURE0 + this->unit);
	glGenTextures(1, &this->textureID);
	glBindTexture(GL_TEXTURE_2D, this->textureID);
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);
	glGenerateMipmap(GL_TEXTURE_2D);
	stbi_image_free(data);

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
}

Texture::~Texture()
{
	glDeleteTextures(1, &this->textureID);
}

unsigned char* Texture::loadImage(const std::string& file, bool flipVertically, int& width, int& height)
{
	int channels = 0;
	stbi_set_flip_vertically_on_load(flipVertically);
	unsigned char* data = stbi_load(file.c_str(), &width, &height, &channels, 4);
	if (data == nullptr) {
		throw std::runtime_error("Unable to load texture " + file + ": " + stbi_failure_reason());
	}
	return data;
}

void Texture::takeNextUnit()
{
	this->unit = unitCounter % getMaxUnits();
	unitCounter++;
}

void Texture::bind() const
{
	glActiveTexture(GL_TEXTURE0 + this->unit);
	glBindTexture(this->target, this->textureID);
}

int Texture::getUnit() const
{
	return this->unit;
}

int Texture::getMaxUnits()
{
	GLint units = 0;
	glGetIntegerv(GL_MAX_TEXTURE_IMAGE_UNITS, &units);
	return units;
}
