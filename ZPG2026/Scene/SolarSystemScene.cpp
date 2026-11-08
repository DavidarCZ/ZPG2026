/**
 * @file SolarSystemScene.cpp
 *
 * @author SKL0067
 **/
#include "Scene.h"

class SolarSystemScene : public Scene
{
public:
	SolarSystemScene() : Scene("Solar system (cv4, cv6)") {}

	void build() override
	{
		setCameraStart({ 0.0f, 4.0f, 11.0f }, { 0.0f, 0.0f, 0.0f });

		const glm::vec3 axisZ(0.0f, 0.0f, 1.0f);
		const Material planet = Material().setAmbient(glm::vec3(0.05f)).setDiffuse(glm::vec3(1.0f)).setSpecular(glm::vec3(0.3f));
		const Material metal = Material().setDiffuse(glm::vec3(0.9f)).setSpecular(glm::vec3(0.8f)).setShininess(64.0f);

		addPointLight({ 0.0f, 0.0f, 0.0f }, glm::vec3(1.0f), 1.2f);
		add(Mesh::SUN, Shading::CONSTANT).spin(10.0f).scale(1.5f).vertexColors();

		DrawableObject& earthOrbit = addPivot().spin(15.0f).translate({ 5.0f, 0.0f, 0.0f });

		add(Mesh::EARTH, Shading::PHONG).attachTo(earthOrbit)
			.rotate(23.5f, axisZ).spin(60.0f).scale(0.5f)
			.material(planet).shininess(16.0f).vertexColors();

		add(Mesh::MOON, Shading::BLINN).attachTo(earthOrbit)
			.spin(70.0f).translate({ 1.2f, 0.0f, 0.0f }).spin(20.0f).scale(0.15f)
			.material(planet).shininess(8.0f).vertexColors();

		add(Mesh::ROCKET, Shading::PHONG).attachTo(earthOrbit)
			.rotate(30.0f, axisZ).spin(90.0f).translate({ 0.0f, 0.0f, 0.85f }).rotate(-90.0f, axisZ).scale(0.15f)
			.material(metal).vertexColors();

		add(Mesh::ROCKET, Shading::BLINN)
			.spin(-25.0f).translate({ 0.0f, 0.6f, 3.0f }).rotate(90.0f, axisZ).scale(0.25f)
			.material(metal).shininess(128.0f).vertexColors();

		addSignature().translate({ 0.0f, -3.0f, 0.0f }).scale(1.5f);
	}
};

REGISTER_SCENE(SolarSystemScene, 5)
