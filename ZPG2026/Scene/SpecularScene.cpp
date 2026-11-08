/**
 * @file SpecularScene.cpp
 *
 * @author SKL0067
 **/
#include "Scene.h"
#include <cmath>

class SpecularScene : public Scene
{
public:
	SpecularScene() : Scene("Specular, shininess 1 - left not clipped (wrong), right clipped (cv7)") {}

	void build() override
	{
		light = &addPointLight({ 0.0f, 0.0f, -2.0f });
		addLightMarker(*light);

		const Material wide = Material(glm::vec3(0.2f, 0.6f, 0.9f)).setAmbient(glm::vec3(0.05f)).setSpecular(glm::vec3(1.0f)).setShininess(1.0f);

		add(Mesh::SPHERE, Shading::PHONG).translate({ -0.6f, 0.0f, 0.0f }).scale(0.45f).material(wide).uniform("clipBackSpecular", 0);
		add(Mesh::SPHERE, Shading::PHONG).translate({ 0.6f, 0.0f, 0.0f }).scale(0.45f).material(wide).uniform("clipBackSpecular", 1);

		addSignature().translate({ 0.0f, -0.9f, 0.0f }).scale(0.2f);
	}

	void animate(float time, float deltaTime) override
	{
		const float t = time * 0.6f;
		light->setPosition({ 2.0f * std::sin(t), 0.4f, -1.0f + 1.5f * std::cos(t) });
	}

private:
	PointLight* light = nullptr;
};

REGISTER_SCENE(SpecularScene, 8)
