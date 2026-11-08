/**
 * @file Texture.h
 *
 * @author SKL0067
 **/
#pragma once

#include <glad/gl.h>
#include <array>
#include <string>

class Texture
{
public:
	explicit Texture(const std::string& file);
	// Faces in the order +X, -X, +Y, -Y, +Z, -Z
	explicit Texture(const std::array<std::string, 6>& cubemapFaces);
	~Texture();

	void bind() const;
	int getUnit() const { return unit; }
	bool isCubemap() const { return target == GL_TEXTURE_CUBE_MAP; }

	static int getMaxUnits();

private:
	static int nextUnit();

	GLuint textureID = 0;
	GLenum target = GL_TEXTURE_2D;
	int unit = 0;
};
