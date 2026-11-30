/**
 * @file NightForestScene.cpp
 *
 * @author SKL0067
 **/
#include "NightForestScene.h"

#include <imgui.h>
#include <cstdio>

const int FIREFLY_COUNT = 40;
const int FIREFLY_GOAL = 10;

NightForestScene::NightForestScene() : Scene("Night forest - catch 10 fireflies by clicking, lamps, flashlight F, edge G (cv7, cv10)")
{
}

void NightForestScene::build()
{
	setCameraStart({ 0.0f, 0.0f, 8.0f });

	night = Material().setAmbient(glm::vec3(0.02f)).setDiffuse(glm::vec3(0.9f)).setSpecular(glm::vec3(0.1f)).setShininess(8.0f);

	addDirectionalLight({ -0.3f, -1.0f, -0.4f }, { 0.35f, 0.4f, 0.65f }, 0.25f);

	for (int i = 0; i < FIREFLY_COUNT; i++) {
		Firefly firefly;
		firefly.light = &addPointLight(randomFireflyPoint(), { 0.75f, 1.0f, 0.35f }, 1.6f, Attenuation{ 1.0f, 0.35f, 0.44f });
		firefly.marker = &addLightMarker(*firefly.light, 0.06f);
		firefly.target = randomFireflyPoint();
		firefly.speed = random(0.6f, 1.4f);
		fireflies.push_back(firefly);
	}

	addLamp({ -3.0f, -1.0f, 1.0f });
	addLamp({ 3.5f, -1.0f, -2.0f });

	addFlashlight();

	add(Mesh::PLAIN_TEXTURED, Shading::PHONG).translate({ 0.0f, -1.0f, 0.0f }).scale({ 20.0f, 1.0f, 20.0f })
		.material(night).color({ 0.6f, 0.7f, 0.6f }).texture("textures/grass.png", 20.0f);

	for (int i = 0; i < 80; i++) {
		add(Mesh::TREE, Shading::PHONG)
			.translate({ random(-20.0f, 20.0f), -1.0f, random(-20.0f, 20.0f) })
			.rotate(random(0.0f, 360.0f))
			.scale(random(0.4f, 0.9f))
			.material(night)
			.treeColors({ random(0.08f, 0.16f), random(0.35f, 0.6f), random(0.08f, 0.14f) });
	}

	for (int i = 0; i < 50; i++) {
		add(Mesh::BUSHES, Shading::PHONG)
			.translate({ random(-20.0f, 20.0f), -1.0f, random(-20.0f, 20.0f) })
			.rotate(random(0.0f, 360.0f))
			.scale(random(0.3f, 0.8f))
			.material(night)
			.color({ 0.15f, 0.5f, 0.12f });
	}

	addSignature(true).translate({ 0.0f, 0.2f, 1.0f }).scale(0.5f)
		.material(night).color({ 0.9f, 0.85f, 0.7f }).shininess(32.0f);
}

void NightForestScene::addLamp(const glm::vec3& groundPosition)
{
	const glm::vec3 bulbPosition = groundPosition + glm::vec3(0.0f, 2.1f, 0.0f);

	Lamp lamp;
	lamp.light = &addSpotLight(bulbPosition, { 0.0f, -1.0f, 0.0f }, 30.0f, 45.0f, { 1.0f, 0.75f, 0.4f }, 2.0f, Attenuation{ 1.0f, 0.14f, 0.07f });
	lamp.light->setEdge(SpotEdge::SMOOTH);
	lamp.pole = &add(Mesh::SPHERE, Shading::PHONG).translate(groundPosition + glm::vec3(0.0f, 1.0f, 0.0f)).scale({ 0.04f, 1.0f, 0.04f })
		.material(night).color({ 0.25f, 0.25f, 0.28f }).shininess(32.0f);
	lamp.bulb = &addLightMarker(*lamp.light, 0.1f);
	lamps.push_back(lamp);
}

void NightForestScene::animate(float time, float deltaTime)
{
	if (!won) {
		playTime += deltaTime;
	}

	for (int i = 0; i < static_cast<int>(fireflies.size()); i++) {
		Firefly& firefly = fireflies[i];
		const glm::vec3 position = firefly.light->getPosition();
		const glm::vec3 toTarget = firefly.target - position;
		const float distance = glm::length(toTarget);
		const float step = firefly.speed * deltaTime;

		if (distance <= step) {
			firefly.light->setPosition(firefly.target);
			firefly.target = randomFireflyPoint();
		}
		else {
			firefly.light->setPosition(position + toTarget / distance * step);
		}
	}
}

void NightForestScene::onClick(ClickMode mode, int objectId, const glm::vec3& worldPosition)
{
	DrawableObject* object = find(objectId);
	if (mode == ClickMode::SELECT && object && (catchFirefly(object) || toggleLamp(object))) {
		return;
	}
	Scene::onClick(mode, objectId, worldPosition);
}

bool NightForestScene::catchFirefly(DrawableObject* object)
{
	for (int i = 0; i < static_cast<int>(fireflies.size()); i++) {
		if (fireflies[i].marker == object) {
			fireflies[i].light->setEnabled(false);
			remove(object);
			fireflies.erase(fireflies.begin() + i);
			caughtFireflies++;
			printf("Firefly caught! %d of %d\n", caughtFireflies, FIREFLY_GOAL);
			if (caughtFireflies == FIREFLY_GOAL) {
				won = true;
				printf("You caught %d fireflies in %.1f s, you win!\n", FIREFLY_GOAL, playTime);
			}
			return true;
		}
	}
	return false;
}

bool NightForestScene::toggleLamp(DrawableObject* object)
{
	for (Lamp& lamp : lamps) {
		if (lamp.pole == object || lamp.bulb == object) {
			lamp.light->setEnabled(!lamp.light->isEnabled());
			printf("Lamp %s\n", lamp.light->isEnabled() ? "on" : "off");
			return true;
		}
	}
	return false;
}

void NightForestScene::drawGui()
{
	ImGui::SetNextWindowPos(ImVec2(10.0f, 10.0f));
	ImGui::Begin("Fireflies", nullptr, ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoInputs | ImGuiWindowFlags_AlwaysAutoResize);
	ImGui::Text("Fireflies caught: %d / %d", caughtFireflies, FIREFLY_GOAL);
	ImGui::Text("Time: %.1f s", playTime);
	ImGui::Text("Left click on a firefly (click mode select, key M)");
	ImGui::End();

	if (won) {
		const ImVec2 screenSize = ImGui::GetIO().DisplaySize;
		ImGui::SetNextWindowPos(ImVec2(screenSize.x * 0.5f, screenSize.y * 0.3f), ImGuiCond_Always, ImVec2(0.5f, 0.5f));
		ImGui::Begin("Win", nullptr, ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoInputs | ImGuiWindowFlags_AlwaysAutoResize);
		ImGui::PushFont(nullptr, 40.0f);
		ImGui::Text("You win! %d fireflies in %.1f s", FIREFLY_GOAL, playTime);
		ImGui::PopFont();
		ImGui::End();
	}
}

glm::vec3 NightForestScene::randomFireflyPoint()
{
	return { random(-14.0f, 14.0f), random(-0.7f, 1.2f), random(-14.0f, 14.0f) };
}
