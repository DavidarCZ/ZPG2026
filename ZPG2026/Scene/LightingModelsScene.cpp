/**
 * @file LightingModelsScene.cpp
 *
 * @author SKL0067
 **/
#include "Scene.h"

class LightingModelsScene : public Scene
{
public:
	LightingModelsScene() : Scene("Lighting models - ambient | lambert / phong | blinn, key R = resize mode (cv6-7)") {}

	void build() override
	{
		addPointLight({ 0.0f, 0.0f, 0.0f });

		const Material blue = Material(glm::vec3(0.385f, 0.647f, 0.812f)).setAmbient(glm::vec3(0.2f));
		add(Mesh::SPHERE, Shading::AMBIENT).translate({ -0.6f, 0.6f, 0.0f }).scale(0.25f).material(blue);
		add(Mesh::SPHERE, Shading::LAMBERT).translate({ 0.6f, 0.6f, 0.0f }).scale(0.25f).material(blue);
		add(Mesh::SPHERE, Shading::PHONG).translate({ -0.6f, -0.6f, 0.0f }).scale(0.25f).material(blue);
		add(Mesh::SPHERE, Shading::BLINN).translate({ 0.6f, -0.6f, 0.0f }).scale(0.25f).material(blue);

		addSignature().translate({ 0.0f, -1.1f, 0.0f }).scale(0.2f);
	}
};

REGISTER_SCENE(LightingModelsScene, 6)
