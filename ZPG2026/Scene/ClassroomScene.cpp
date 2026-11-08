/**
 * @file ClassroomScene.cpp
 *
 * @author SKL0067
 **/
#include "Scene.h"

class ClassroomScene : public Scene
{
public:
	ClassroomScene() : Scene("Classroom EB408 (cv8)") {}

	void build() override
	{
		setCameraStart({ 2.0f, 1.6f, 6.0f }, { -3.2f, 1.5f, 3.5f });
		addSkybox("textures/cubemap");

		addPointLight({ -1.5f, 3.0f, 2.0f }, glm::vec3(1.0f), 0.8f, Attenuation{ 1.0f, 0.05f, 0.01f });
		addPointLight({ 1.5f, 3.0f, 5.5f }, glm::vec3(1.0f), 0.8f, Attenuation{ 1.0f, 0.05f, 0.01f });

		const Material indoor = Material().setAmbient(glm::vec3(0.1f)).setDiffuse(glm::vec3(0.7f)).setSpecular(glm::vec3(0.1f)).setShininess(16.0f);
		const glm::vec3 axisY(0.0f, 1.0f, 0.0f);

		add(Mesh::ROOM, Shading::PHONG).material(indoor).texture("textures/T_EB408.png");

		// The door fits the opening in the back wall (x -3.50 .. -2.41, z = 7.8)
		add(Mesh::DOOR, Shading::PHONG).translate({ -2.41f, 0.0f, 7.80f }).material(indoor).texture("textures/T_door_basecolor.png");

		// The whiteboard model already faces +x, so it hangs on the left wall (inner side at x = -3.30) without rotation
		add(Mesh::WHITEBOARD, Shading::PHONG).translate({ -3.28f, 0.0f, 3.5f })
			.material(indoor).shininess(64.0f).texture("textures/T_Whiteboard_ZPG.png");

		add(Mesh::SHREK, Shading::PHONG).translate({ 0.6f, 0.0f, 1.2f }).rotate(-20.0f, axisY).material(indoor).texture("textures/shrek.png");
		add(Mesh::FIONA, Shading::PHONG).translate({ 1.8f, 0.0f, 1.4f }).rotate(-30.0f, axisY).material(indoor).texture("textures/fiona.png");
		add(Mesh::EARTH, Shading::PHONG).translate({ 2.5f, 1.1f, 3.5f }).spin(30.0f).scale(0.25f).material(indoor).vertexColors();

		// Login faces +z, turned by 90 degrees it faces +x like the whiteboard
		addSignature(true).translate({ -3.24f, 2.55f, 3.5f }).rotate(90.0f, axisY).scale(0.35f).material(indoor).color({ 0.15f, 0.25f, 0.6f });
	}
};

REGISTER_SCENE(ClassroomScene, 10)
