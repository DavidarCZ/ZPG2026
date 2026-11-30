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
#include "../Light/DirectionalLight.h"
#include "../Light/SpotLight.h"
#include "../Material/Material.h"
#include "../Core/Camera.h"
#include "../Patterns/Observer.h"
#include "../Texture/CubemapTexture.h"
#include <string>
#include <vector>

enum class ClickMode {
	SELECT,
	PLACE,
	PATH
};

struct CameraStart
{
	glm::vec3 position = glm::vec3(0.0f, 0.0f, 3.0f);
	float yaw = Settings::Camera::YAW;
	float pitch = Settings::Camera::PITCH;
};

class Scene : public Observer
{
public:
	Scene(const std::string& name);
	virtual ~Scene();

	virtual void build() = 0;
	virtual void animate(float time, float deltaTime) {}
	virtual void onClick(ClickMode mode, int objectId, const glm::vec3& worldPosition);
	virtual void drawGui() {}
	virtual void onKey(int key) {}

	void draw();
	const std::string& getName() const { return name; }
	const CameraStart& getCameraStart() const { return cameraStart; }

	void setCamera(Camera* sceneCamera);
	void update(Observable* observable) override;

	DrawableObject& add(Mesh mesh, Shading shading);
	DrawableObject& add(DrawableObject* object);
	DrawableObject& addInstanced(Mesh mesh, const std::vector<glm::mat4>& instanceMatrices);
	DrawableObject& addPivot();
	DrawableObject& addClock();
	DrawableObject& addSignature(bool lit = false);
	void addSkybox(const std::string& cubemapFolder);

	PointLight& addPointLight(const glm::vec3& position, const glm::vec3& color = glm::vec3(1.0f), float intensity = 1.0f,
		const Attenuation& attenuation = Attenuation());
	DirectionalLight& addDirectionalLight(const glm::vec3& direction, const glm::vec3& color = glm::vec3(1.0f), float intensity = 1.0f);
	SpotLight& addSpotLight(const glm::vec3& position, const glm::vec3& direction, float cutOffDegrees, float outerCutOffDegrees, const glm::vec3& color = glm::vec3(1.0f),
		float intensity = 1.0f, const Attenuation& attenuation = Attenuation());
	void addFlashlight();
	void toggleFlashlight();
	void cycleFlashlightEdge();
	DrawableObject& addLightMarker(const PointLight& light, float size = 0.03f);

	DrawableObject* find(int id) const;
	void remove(DrawableObject* object);

	void setCameraStart(const glm::vec3& position);
	void setCameraStart(const glm::vec3& position, const glm::vec3& target);

	float random(float min, float max);

private:
	int findFreeId() const;

	std::string name;
	CameraStart cameraStart;
	Camera* camera = nullptr;
	RenderContext context;
	DrawableObject* skybox = nullptr;
	std::vector<DrawableObject*> objects;
	std::vector<Light*> lights;
	SpotLight* flashlight = nullptr;
};
