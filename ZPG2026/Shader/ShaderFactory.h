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
	PHONG_INSTANCED,
	CLOCK,
	SKYBOX
};

class ShaderFactory
{
public:
	static ShaderProgram* create(Shading shading);
};
