/**
 * @file ForestScene.cpp
 *
 * @author SKL0067
 **/
#include "Scene.h"

class ForestScene : public Scene
{
public:
	ForestScene() : Scene("Forest - walk with WASD, look with the right mouse button (cv3-5)") {}

	void build() override
	{
		setCameraStart({ 0.0f, 0.0f, 8.0f });

		const glm::vec3 sunPosition(10.0f, 15.0f, -15.0f);
		addPointLight(sunPosition);

		const Material daylight = Material().setAmbient(glm::vec3(0.35f)).setDiffuse(glm::vec3(0.75f)).setSpecular(glm::vec3(0.05f)).setShininess(8.0f);

		add(Mesh::SPHERE, Shading::CONSTANT).translate(sunPosition).scale(2.0f).color({ 1.0f, 0.72f, 0.12f });
		add(Mesh::PLAIN, Shading::PHONG).translate({ 0.0f, -1.0f, 0.0f }).scale({ 20.0f, 1.0f, 20.0f })
			.material(daylight).color({ 0.20f, 0.38f, 0.12f });

		for (int i = 0; i < 74; i++) {
			add(Mesh::TREE, Shading::PHONG)
				.translate({ random(-20.0f, 20.0f), -1.0f, random(-20.0f, 20.0f) })
				.rotate(random(0.0f, 360.0f))
				.scale(random(0.5f, 1.2f))
				.material(daylight)
				.treeColors({ random(0.08f, 0.2f), random(0.4f, 0.65f), random(0.06f, 0.15f) });
		}

		for (int i = 0; i < 50; i++) {
			add(Mesh::BUSHES, Shading::PHONG)
				.translate({ random(-20.0f, 20.0f), -1.0f, random(-20.0f, 20.0f) })
				.rotate(random(0.0f, 360.0f))
				.scale(random(0.3f, 0.8f))
				.material(daylight)
				.color({ 0.18f, 0.52f, 0.12f });
		}

		const glm::vec3 clockPositions[] = { { 0.0f, 1.6f, -3.0f }, { 8.0f, 1.6f, -12.0f }, { -7.0f, 1.6f, -10.0f }, { -12.0f, 1.6f, 5.0f }, { -5.0f, 1.6f, 12.0f } };
		const float clockAngles[] = { 180.0f, 90.0f, 45.0f, -90.0f, -135.0f };
		for (int i = 0; i < 5; i++) {
			addClock().translate(clockPositions[i]).rotate(clockAngles[i]).scale({ -0.75f, 0.75f, 0.75f });
		}

		addSignature().translate({ 0.0f, 6.0f, -15.0f }).scale(4.0f);
	}
};

REGISTER_SCENE(ForestScene, 4)
