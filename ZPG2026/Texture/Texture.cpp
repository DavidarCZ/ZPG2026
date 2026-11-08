/**
 * @file Texture.cpp
 *
 * @author SKL0067
 **/
#include "Texture.h"

#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>

#include <stdexcept>

namespace {
	unsigned char* loadImage(const std::string& file, bool flip, int& width, int& height)
	{
		int channels = 0;
		stbi_set_flip_vertically_on_load(flip);
		unsigned char* data = stbi_load(file.c_str(), &width, &height, &channels, 4);
		if (!data) {
			throw std::runtime_error("Unable to load texture " + file + ": " + stbi_failure_reason());
		}
		return data;
	}
}

Texture::Texture(const std::string& file)
{
	this->target = GL_TEXTURE_2D;
	this->unit = nextUnit();

	int width = 0, height = 0;
	unsigned char* data = loadImage(file, true, width, height);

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

Texture::Texture(const std::array<std::string, 6>& cubemapFaces)
{
	this->target = GL_TEXTURE_CUBE_MAP;
	this->unit = nextUnit();

	glActiveTexture(GL_TEXTURE0 + this->unit);
	glGenTextures(1, &this->textureID);
	glBindTexture(GL_TEXTURE_CUBE_MAP, this->textureID);

	for (int i = 0; i < 6; i++) {
		int width = 0, height = 0;
		unsigned char* data = loadImage(cubemapFaces.at(i), false, width, height);
		glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_X + i, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);
		stbi_image_free(data);
	}

	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);
	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
}

Texture::~Texture()
{
	glDeleteTextures(1, &this->textureID);
}

void Texture::bind() const
{
	glActiveTexture(GL_TEXTURE0 + this->unit);
	glBindTexture(this->target, this->textureID);
}

int Texture::getMaxUnits()
{
	GLint units = 0;
	glGetIntegerv(GL_MAX_TEXTURE_IMAGE_UNITS, &units);
	return units;
}

int Texture::nextUnit()
{
	// Every texture gets its own unit until they run out, then they are shared
	static int counter = 0;
	return counter++ % getMaxUnits();
}
