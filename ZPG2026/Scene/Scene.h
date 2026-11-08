/**
 * @file Scene.h
 *
 * @author SKL0067
 **/
#pragma once

#include "../Object/DrawableObject.h"
#include "../Model/ModelFactory.h"
#include "../Shader/ShaderFactory.h"
#include "../Light/PointLight.h"
#include "../Material/Material.h"
#include "../Core/Camera.h"
#include "../Patterns/Observer.h"
#include "SceneRegistry.h"
#include <random>
#include <string>
#include <vector>

struct CameraStart
{
	glm::vec3 position = glm::vec3(0.0f, 0.0f, 3.0f);
	float yaw = Settings::Camera::YAW;
	float pitch = Settings::Camera::PITCH;
};

class Scene : public Observer
{
public:
	explicit Scene(const std::string& name);
	virtual ~Scene();

	virtual void build() = 0;
	virtual void animate(float time, float deltaTime) {}

	void draw();
	const std::string& getName() const { return name; }
	const CameraStart& getCameraStart() const { return cameraStart; }

	void setCamera(Camera* sceneCamera);
	void update(Observable* observable) override;

	DrawableObject& add(Mesh mesh, Shading shading);
	DrawableObject& add(DrawableObject* object);
	DrawableObject& addPivot();
	DrawableObject& addClock();
	DrawableObject& addSignature(bool lit = false);
	// Folder with posx, negx, posy, negy, posz, negz .jpg
	void addSkybox(const std::string& cubemapFolder);

	PointLight& addPointLight(const glm::vec3& position, const glm::vec3& color = glm::vec3(1.0f), float intensity = 1.0f,
		const Attenuation& attenuation = Attenuation());
	DrawableObject& addLightMarker(const PointLight& light, float size = 0.03f);

	void setCameraStart(const glm::vec3& position);
	void setCameraStart(const glm::vec3& position, const glm::vec3& target);

	float random(float min, float max);

private:
	std::string name;
	CameraStart cameraStart;
	Camera* camera = nullptr;
	RenderContext context;
	DrawableObject* skybox = nullptr;
	std::vector<DrawableObject*> objects;
	std::vector<PointLight*> lights;
	std::mt19937 randomGenerator{ 2026 };
};
