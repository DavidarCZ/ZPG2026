/**
 * @file ShaderFactory.h
 *
 * @author SKL0067
 **/
#pragma once

#include "ShaderProgram.h"

enum class Shading {
	NORMALS,
	RED,
	GREEN,
	BLUE,
	CONSTANT,
	AMBIENT,
	LAMBERT,
	PHONG,
	BLINN,
	PHONG_WRONG_NORMALS,
	PHONG_INSTANCED,
	CLOCK,
	UV,
	SKYBOX
};

class ShaderFactory
{
public:
	static ShaderProgram* create(Shading shading);
};
