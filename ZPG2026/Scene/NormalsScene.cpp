/**
 * @file NormalsScene.cpp
 *
 * @author SKL0067
 **/
#include "Scene.h"
#include <cmath>

class NormalsScene : public Scene
{
public:
	NormalsScene() : Scene("Normals - left M*n (wrong), right inverse transpose (correct) (cv7)") {}

	void build() override
	{
		light = &addPointLight({ 0.0f, 1.0f, 2.0f });
		addLightMarker(*light);

		const Material orange = Material(glm::vec3(0.9f, 0.45f, 0.2f)).setSpecular(glm::vec3(0.6f));
		const glm::vec3 ellipsoid(0.55f, 0.18f, 0.18f);
		const glm::vec3 suzi(0.45f, 0.18f, 0.25f);
		const glm::vec3 axisZ(0.0f, 0.0f, 1.0f);

		add(Mesh::SPHERE, Shading::PHONG_WRONG_NORMALS).translate({ -0.6f, 0.35f, 0.0f }).rotate(30.0f, axisZ).scale(ellipsoid).material(orange);
		add(Mesh::SUZI_SMOOTH, Shading::PHONG_WRONG_NORMALS).translate({ -0.6f, -0.4f, 0.0f }).scale(suzi).material(orange);

		add(Mesh::SPHERE, Shading::PHONG).translate({ 0.6f, 0.35f, 0.0f }).rotate(30.0f, axisZ).scale(ellipsoid).material(orange);
		add(Mesh::SUZI_SMOOTH, Shading::PHONG).translate({ 0.6f, -0.4f, 0.0f }).scale(suzi).material(orange);

		addSignature().translate({ 0.0f, -1.05f, 0.0f }).scale(0.2f);
	}

	void animate(float time, float deltaTime) override
	{
		const float t = time * 0.8f;
		light->setPosition({ 1.5f * std::sin(t), 0.6f * std::cos(t * 0.7f), 1.2f + 0.4f * std::cos(t) });
	}

private:
	PointLight* light = nullptr;
};

REGISTER_SCENE(NormalsScene, 7)
