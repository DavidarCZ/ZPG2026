/**
 * @file ForestScene.cpp
 *
 * @author SKL0067
 **/
#include "ForestScene.h"

#include "../Transformation/TransformLineMovement.h"
#include <imgui.h>
#include <cstdio>

const int TREE_INSTANCES = 1000;
const int BUSH_INSTANCES = 10000;
const float FOREST_SIZE = 60.0f;

ForestScene::ForestScene() : Scene("Forest - collect gifts, plant trees, moving models, instanced trees and bushes (cv3-5, cv9, cv11)")
{
}

glm::mat4 ForestScene::randomInstanceMatrix(float minScale, float maxScale)
{
	glm::mat4 matrix = glm::translate(glm::mat4(1.0f), glm::vec3(random(-FOREST_SIZE, FOREST_SIZE), -1.0f, random(-FOREST_SIZE, FOREST_SIZE)));
	matrix = glm::rotate(matrix, glm::radians(random(0.0f, 360.0f)), glm::vec3(0.0f, 1.0f, 0.0f));
	return glm::scale(matrix, glm::vec3(random(minScale, maxScale)));
}

void ForestScene::drawGui()
{
	ImGui::SetNextWindowPos(ImVec2(10.0f, 10.0f));
	ImGui::Begin("Instancing", nullptr, ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoInputs | ImGuiWindowFlags_AlwaysAutoResize);
	ImGui::Text("Instancing: %d trees + %d bushes, 2 draw calls (glDrawArraysInstanced)", TREE_INSTANCES, BUSH_INSTANCES);
	ImGui::Text("Gifts collected: %d, %.0f FPS", collectedGifts, ImGui::GetIO().Framerate);
	ImGui::End();
}

void ForestScene::build()
{
	setCameraStart({ 0.0f, 0.0f, 8.0f });

	const glm::vec3 sunPosition(10.0f, 15.0f, -15.0f);
	addPointLight(sunPosition);

	daylight = Material().setAmbient(glm::vec3(0.35f)).setDiffuse(glm::vec3(0.75f)).setSpecular(glm::vec3(0.05f)).setShininess(8.0f);

	add(Mesh::SPHERE, Shading::CONSTANT).translate(sunPosition).scale(2.0f).color({ 1.0f, 0.72f, 0.12f });
	ground = &add(Mesh::PLAIN, Shading::PHONG).translate({ 0.0f, -1.0f, 0.0f }).scale({ FOREST_SIZE, 1.0f, FOREST_SIZE })
		.material(daylight).color({ 0.20f, 0.38f, 0.12f });

	std::vector<glm::mat4> trees;
	for (int i = 0; i < TREE_INSTANCES; i++) {
		trees.push_back(randomInstanceMatrix(0.5f, 1.2f));
	}
	addInstanced(Mesh::TREE, trees).material(daylight).treeColors({ 0.14f, 0.52f, 0.1f });

	std::vector<glm::mat4> bushes;
	for (int i = 0; i < BUSH_INSTANCES; i++) {
		bushes.push_back(randomInstanceMatrix(0.3f, 0.8f));
	}
	addInstanced(Mesh::BUSHES, bushes).material(daylight).color({ 0.18f, 0.52f, 0.12f });

	addClock().translate({ 0.0f, 1.6f, -3.0f }).rotate(180.0f).scale({ -0.75f, 0.75f, 0.75f });
	addClock().translate({ 8.0f, 1.6f, -12.0f }).rotate(90.0f).scale({ -0.75f, 0.75f, 0.75f });
	addClock().translate({ -7.0f, 1.6f, -10.0f }).rotate(45.0f).scale({ -0.75f, 0.75f, 0.75f });
	addClock().translate({ -12.0f, 1.6f, 5.0f }).rotate(-90.0f).scale({ -0.75f, 0.75f, 0.75f });
	addClock().translate({ -5.0f, 1.6f, 12.0f }).rotate(-135.0f).scale({ -0.75f, 0.75f, 0.75f });

	addSignature().translate({ 0.0f, 6.0f, -15.0f }).scale(4.0f);

	const glm::vec3 giftPositions[] = {
		{ -1.5f, -1.0f, 4.0f }, { 2.0f, -1.0f, 3.0f }, { 0.5f, -1.0f, 0.5f }, { -3.0f, -1.0f, 1.0f },
		{ 3.5f, -1.0f, -1.0f }, { -2.0f, -1.0f, -3.5f }, { 1.5f, -1.0f, -5.0f }, { 5.0f, -1.0f, 5.5f }
	};
	for (int i = 0; i < 8; i++) {
		DrawableObject& gift = add(Mesh::GIFT, Shading::PHONG).translate(giftPositions[i]).rotate(45.0f * i).scale(1.5f)
			.material(daylight).color({ 0.85f, 0.1f, 0.15f }).shininess(32.0f);
		gifts.push_back(&gift);
	}
}

void ForestScene::onClick(ClickMode mode, int objectId, const glm::vec3& worldPosition)
{
	if (mode == ClickMode::SELECT) {
		select(objectId);
		return;
	}

	if (find(objectId) != ground) {
		printf("Click on the ground to place something.\n");
		return;
	}

	if (mode == ClickMode::PLACE) {
		plantTree(worldPosition);
	}
	else {
		addPathPoint(worldPosition);
	}
}

void ForestScene::select(int objectId)
{
	DrawableObject* object = find(objectId);
	if (!object) {
		printf("Nothing selected (sky)\n");
	}
	else if (takeFrom(gifts, object)) {
		remove(object);
		collectedGifts++;
		printf("Gift id %d collected (%d collected, %d left)\n", objectId, collectedGifts, static_cast<int>(gifts.size()));
	}
	else if (takeFrom(movingModels, object)) {
		remove(object);
		printf("Moving model id %d removed\n", objectId);
	}
	else {
		printf("Selected object id %d (only gifts and moving models react)\n", objectId);
	}
}

void ForestScene::plantTree(const glm::vec3& position)
{
	DrawableObject& tree = add(Mesh::TREE, Shading::PHONG)
		.translate(position)
		.rotate(random(0.0f, 360.0f))
		.scale(random(0.5f, 1.0f))
		.material(daylight)
		.treeColors({ random(0.08f, 0.2f), random(0.4f, 0.65f), random(0.06f, 0.15f) });
	printf("Tree id %d planted at [%f, %f, %f]\n", tree.getId(), position.x, position.y, position.z);
}

void ForestScene::addPathPoint(const glm::vec3& position)
{
	add(Mesh::SPHERE, Shading::CONSTANT).translate(position).scale(0.08f).color({ 1.0f, 0.9f, 0.1f });

	if (!hasPathStart) {
		pathStart = position;
		hasPathStart = true;
		printf("Path start set, click the end point.\n");
		return;
	}

	const float speed = 2.0f;
	const float secondsPerTrip = glm::max(glm::length(position - pathStart) / speed, 0.5f);
	DrawableObject& model = add(Mesh::SUZI_SMOOTH, Shading::PHONG)
		.transform(new TransformLineMovement(pathStart, position, secondsPerTrip))
		.translate({ 0.0f, 0.4f, 0.0f })
		.scale(0.4f)
		.material(daylight).color({ 0.95f, 0.55f, 0.1f }).shininess(32.0f);
	movingModels.push_back(&model);
	hasPathStart = false;
	printf("Moving model id %d created, click it in the select mode to remove it.\n", model.getId());
}

bool ForestScene::takeFrom(std::vector<DrawableObject*>& list, DrawableObject* object)
{
	for (int i = 0; i < static_cast<int>(list.size()); i++) {
		if (list[i] == object) {
			list.erase(list.begin() + i);
			return true;
		}
	}
	return false;
}
