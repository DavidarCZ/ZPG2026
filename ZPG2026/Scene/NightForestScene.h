/**
 * @file NightForestScene.h
 *
 * @author SKL0067
 **/
#pragma once

#include "Scene.h"

struct Firefly
{
	PointLight* light = nullptr;
	DrawableObject* marker = nullptr;
	glm::vec3 target = glm::vec3(0.0f);
	float speed = 1.0f;
};

struct Lamp
{
	SpotLight* light = nullptr;
	DrawableObject* pole = nullptr;
	DrawableObject* bulb = nullptr;
};

class NightForestScene : public Scene
{
public:
	NightForestScene();
	void build() override;
	void animate(float time, float deltaTime) override;
	void onClick(ClickMode mode, int objectId, const glm::vec3& worldPosition) override;
	void drawGui() override;

private:
	glm::vec3 randomFireflyPoint();
	void addLamp(const glm::vec3& groundPosition);
	bool catchFirefly(DrawableObject* object);
	bool toggleLamp(DrawableObject* object);

	Material night;
	std::vector<Firefly> fireflies;
	std::vector<Lamp> lamps;
	int caughtFireflies = 0;
	float playTime = 0.0f;
	bool won = false;
};
