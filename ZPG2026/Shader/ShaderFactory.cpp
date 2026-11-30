/**
 * @file ShaderFactory.cpp
 *
 * @author SKL0067
 **/
#include "ShaderFactory.h"

ShaderProgram* ShaderFactory::create(Shading shading)
{
	switch (shading) {
	case Shading::NORMALS:				return new ShaderProgram("shaders/basic.vert", "shaders/basic.frag");
	case Shading::RED:					return new ShaderProgram("shaders/basic.vert", "shaders/basic_red.frag");
	case Shading::GREEN:				return new ShaderProgram("shaders/basic.vert", "shaders/basic_green.frag");
	case Shading::BLUE:					return new ShaderProgram("shaders/basic.vert", "shaders/basic_blue.frag");
	case Shading::CONSTANT:				return new ShaderProgram("shaders/lit.vert", "shaders/constant.frag");
	case Shading::AMBIENT:				return new ShaderProgram("shaders/lit.vert", "shaders/ambient.frag");
	case Shading::LAMBERT:				return new ShaderProgram("shaders/lit.vert", "shaders/lambert.frag");
	case Shading::PHONG:				return new ShaderProgram("shaders/lit.vert", "shaders/phong.frag");
	case Shading::BLINN:				return new ShaderProgram("shaders/lit.vert", "shaders/blinn.frag");
	case Shading::PHONG_WRONG_NORMALS:	return new ShaderProgram("shaders/lit_wrong_normals.vert", "shaders/phong.frag");
	case Shading::PHONG_INSTANCED:		return new ShaderProgram("shaders/lit_instanced.vert", "shaders/phong.frag");
	case Shading::CLOCK:				return new ShaderProgram("shaders/clock.vert", "shaders/clock.frag");
	case Shading::UV:					return new ShaderProgram("shaders/lit.vert", "shaders/uv.frag");
	case Shading::SKYBOX:				return new ShaderProgram("shaders/skybox.vert", "shaders/skybox.frag");
	}
	return nullptr;
}
