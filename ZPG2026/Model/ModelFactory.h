/**
 * @file ModelFactory.h
 *
 * @author SKL0067
 **/
#pragma once

#include "Model.h"
#include <string>

enum class Mesh {
	TRIANGLE,
	RECTANGLE,
	PLAIN,
	SPHERE,
	SUZI_FLAT,
	SUZI_SMOOTH,
	TREE,
	BUSHES,
	GIFT,
	LOGIN,
	CLOCK,
	SUN,
	EARTH,
	MOON,
	ROCKET,
	PLAIN_TEXTURED,
	SHREK,
	FIONA,
	TOILET,
	SKYBOX,
	WHITEBOARD,
	ROOM,
	DOOR,
	WALL
};

class ModelFactory
{
public:
	static Model* create(Mesh mesh);

private:
	static Model* load(const std::string& file);
};
