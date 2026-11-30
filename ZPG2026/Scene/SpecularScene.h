/**
 * @file SpecularScene.h
 *
 * @author SKL0067
 **/
#pragma once

#include "Scene.h"

class SpecularScene : public Scene
{
public:
	SpecularScene();
	void build() override;
	void animate(float time, float deltaTime) override;

private:
	PointLight* light = nullptr;
};
