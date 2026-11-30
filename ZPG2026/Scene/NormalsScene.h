/**
 * @file NormalsScene.h
 *
 * @author SKL0067
 **/
#pragma once

#include "Scene.h"

class NormalsScene : public Scene
{
public:
	NormalsScene();
	void build() override;
	void animate(float time, float deltaTime) override;

private:
	PointLight* light = nullptr;
};
