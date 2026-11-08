/**
 * @file TextureScene.cpp
 *
 * @author SKL0067
 **/
#include "Scene.h"

class TextureScene : public Scene
{
public:
	TextureScene() : Scene("Textures and skybox - every texture in its own texture unit (cv8)") {}

	void build() override
	{
		setCameraStart({ 0.0f, 1.6f, 6.0f }, { 0.0f, 1.0f, 0.0f });
		addSkybox("textures/cubemap");
		addPointLight({ 2.0f, 5.0f, 5.0f });

		const Material day = Material().setAmbient(glm::vec3(0.35f)).setDiffuse(glm::vec3(0.8f)).setSpecular(glm::vec3(0.2f)).setShininess(16.0f);

		add(Mesh::PLAIN_TEXTURED, Shading::PHONG).scale({ 8.0f, 1.0f, 8.0f }).material(day).texture("textures/wooden_fence.png", 4.0f);

		add(Mesh::SHREK, Shading::PHONG).translate({ -1.8f, 0.0f, 0.0f }).material(day).texture("textures/shrek.png");
		add(Mesh::FIONA, Shading::PHONG).translate({ 0.6f, 0.0f, 0.0f }).material(day).texture("textures/fiona.png");
		add(Mesh::TOILET, Shading::BLINN).translate({ 2.6f, 0.0f, 0.0f }).scale(0.5f).material(day).texture("textures/toiled.jpg");

		add(Mesh::PLAIN_TEXTURED, Shading::PHONG).translate({ -4.5f, 1.0f, -2.0f }).rotate(90.0f, { 1.0f, 0.0f, 0.0f }).scale(0.8f);

		addSignature().translate({ 0.0f, 2.6f, -2.0f }).scale(0.6f);
	}
};

REGISTER_SCENE(TextureScene, 11)
