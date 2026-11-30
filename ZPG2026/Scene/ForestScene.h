/**
 * @file ForestScene.h
 *
 * @author SKL0067
 **/
#pragma once

#include "Scene.h"

class ForestScene : public Scene
{
public:
	ForestScene();
	void build() override;
	void onClick(ClickMode mode, int objectId, const glm::vec3& worldPosition) override;
	void drawGui() override;

private:
	glm::mat4 randomInstanceMatrix(float minScale, float maxScale);
	void select(int objectId);
	void plantTree(const glm::vec3& position);
	void addPathPoint(const glm::vec3& position);
	bool takeFrom(std::vector<DrawableObject*>& list, DrawableObject* object);

	Material daylight;
	DrawableObject* ground = nullptr;
	std::vector<DrawableObject*> gifts;
	std::vector<DrawableObject*> movingModels;
	int collectedGifts = 0;
	bool hasPathStart = false;
	glm::vec3 pathStart = glm::vec3(0.0f);
};
