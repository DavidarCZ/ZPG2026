/**
 * @file ShaderFactory.h
 *
 * @author SKL0067
 **/
#pragma once

#include "ShaderProgram.h"

enum class Shading {
	NORMALS,
	CONSTANT,
	AMBIENT,
	LAMBERT,
	PHONG,
	BLINN,
	PHONG_WRONG_NORMALS,
	CLOCK,
	UV,
	SKYBOX
};

class ShaderFactory
{
public:
	static ShaderProgram* create(Shading shading);
};
