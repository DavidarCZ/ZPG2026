/**
 * @file NightForestScene.cpp
 *
 * @author SKL0067
 **/
#include "Scene.h"
#include <cmath>

class NightForestScene : public Scene
{
public:
	NightForestScene() : Scene("Night forest - firefly point light with attenuation (cv7)") {}

	void build() override
	{
		setCameraStart({ 0.0f, 0.0f, 8.0f });

		firefly = &addPointLight({ 0.0f, 0.0f, 4.0f }, { 0.75f, 1.0f, 0.35f }, 1.6f, Attenuation{ 1.0f, 0.35f, 0.44f });
		addLightMarker(*firefly, 0.04f);

		const Material night = Material().setAmbient(glm::vec3(0.02f)).setDiffuse(glm::vec3(0.9f)).setSpecular(glm::vec3(0.1f)).setShininess(8.0f);

		add(Mesh::PLAIN, Shading::PHONG).translate({ 0.0f, -1.0f, 0.0f }).scale({ 20.0f, 1.0f, 20.0f })
			.material(night).color({ 0.15f, 0.30f, 0.10f });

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

	void animate(float time, float deltaTime) override
	{
		const glm::vec3 center(0.0f, -0.2f, 3.0f);
		firefly->setPosition(center + glm::vec3(3.5f * std::sin(0.35f * time), 0.5f * std::sin(1.3f * time), 2.5f * std::sin(0.5f * time + 1.0f)));
	}

private:
	PointLight* firefly = nullptr;
};

REGISTER_SCENE(NightForestScene, 9)
