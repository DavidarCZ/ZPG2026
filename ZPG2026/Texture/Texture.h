/**
 * @file Texture.h
 *
 * @author SKL0067
 **/
#pragma once

#include <glad/gl.h>
#include <string>

class Texture
{
public:
	Texture(const std::string& file);
	virtual ~Texture();

	void bind() const;
	int getUnit() const;

	static int getMaxUnits();

protected:
	Texture();
	unsigned char* loadImage(const std::string& file, bool flipVertically, int& width, int& height);
	void takeNextUnit();

	GLuint textureID = 0;
	GLenum target = GL_TEXTURE_2D;
	int unit = 0;

private:
	static int unitCounter;
};
