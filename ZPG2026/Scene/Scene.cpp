/**
 * @file Scene.cpp
 *
 * @author SKL0067
 **/
#include "Scene.h"

#include "../Object/ClockDrawableObject.h"
#include "../Object/InstancedObject.h"
#include "../Object/SkyboxObject.h"
#include "../Transformation/TransformFollowLight.h"
#include <cmath>
#include <cstdio>
#include <cstdlib>

Scene::Scene(const std::string& name) : name(name)
{
}

Scene::~Scene()
{
	if (camera) {
		camera->removeObserver(this);
	}
	for (DrawableObject* object : objects) {
		delete object;
	}
	for (Light* light : lights) {
		delete light;
	}
	delete skybox;
}

void Scene::draw()
{
	context.lights = &lights;
	if (skybox) {
		glStencilFunc(GL_ALWAYS, 0, 0xFF);
		skybox->draw(context);
	}
	for (DrawableObject* object : objects) {
		glStencilFunc(GL_ALWAYS, object->getId(), 0xFF);
		object->draw(context);
	}
}

void Scene::onClick(ClickMode mode, int objectId, const glm::vec3& worldPosition)
{
	if (mode != ClickMode::SELECT) {
		printf("This scene does not support placing objects, try the forest (key 1).\n");
	}
	else if (find(objectId)) {
		printf("Selected object id %d\n", objectId);
	}
	else {
		printf("Nothing selected (background)\n");
	}
}

DrawableObject* Scene::find(int id) const
{
	if (id == 0) {
		return nullptr;
	}
	for (DrawableObject* object : objects) {
		if (object->getId() == id) {
			return object;
		}
	}
	return nullptr;
}

void Scene::remove(DrawableObject* object)
{
	for (int i = 0; i < static_cast<int>(objects.size()); i++) {
		if (objects[i] == object) {
			objects.erase(objects.begin() + i);
			delete object;
			return;
		}
	}
}

int Scene::findFreeId() const
{
	for (int id = 1; id <= 255; id++) {
		if (!find(id)) {
			return id;
		}
	}
	return 0;
}

void Scene::setCamera(Camera* sceneCamera)
{
	if (camera == sceneCamera) {
		return;
	}

	if (camera) {
		camera->removeObserver(this);
	}

	camera = sceneCamera;
	if (camera) {
		camera->registerObserver(this);
		update(camera);
	}
}

void Scene::update(Observable* observable)
{
	if (observable != camera || !camera) {
		return;
	}

	context.viewMatrix = camera->getViewMatrix();
	context.projectionMatrix = camera->getProjectionMatrix();
	context.cameraPosition = camera->getPosition();

	if (flashlight) {
		flashlight->setPosition(camera->getPosition());
		flashlight->setDirection(camera->getFront());
	}
}

DrawableObject& Scene::add(Mesh mesh, Shading shading)
{
	return add(new DrawableObject(ShaderFactory::create(shading), ModelFactory::create(mesh)));
}

DrawableObject& Scene::add(DrawableObject* object)
{
	object->setId(findFreeId());
	objects.push_back(object);
	return *object;
}

DrawableObject& Scene::addInstanced(Mesh mesh, const std::vector<glm::mat4>& instanceMatrices)
{
	return add(new InstancedObject(ShaderFactory::create(Shading::PHONG_INSTANCED), ModelFactory::create(mesh), instanceMatrices));
}

DrawableObject& Scene::addPivot()
{
	return add(new DrawableObject(nullptr, nullptr));
}

DrawableObject& Scene::addClock()
{
	return add(new ClockDrawableObject(ShaderFactory::create(Shading::CLOCK), ModelFactory::create(Mesh::CLOCK)));
}

DrawableObject& Scene::addSignature(bool lit)
{
	return add(Mesh::LOGIN, lit ? Shading::PHONG : Shading::NORMALS);
}

PointLight& Scene::addPointLight(const glm::vec3& position, const glm::vec3& color, float intensity, const Attenuation& attenuation)
{
	PointLight* light = new PointLight(position, color, intensity, attenuation);
	lights.push_back(light);
	return *light;
}

DirectionalLight& Scene::addDirectionalLight(const glm::vec3& direction, const glm::vec3& color, float intensity)
{
	DirectionalLight* light = new DirectionalLight(direction, color, intensity);
	lights.push_back(light);
	return *light;
}

SpotLight& Scene::addSpotLight(const glm::vec3& position, const glm::vec3& direction, float cutOffDegrees, float outerCutOffDegrees,
	const glm::vec3& color, float intensity, const Attenuation& attenuation)
{
	SpotLight* light = new SpotLight(position, direction, cutOffDegrees, outerCutOffDegrees, color, intensity, attenuation);
	lights.push_back(light);
	return *light;
}

void Scene::addFlashlight()
{
	flashlight = &addSpotLight(glm::vec3(0.0f), glm::vec3(0.0f, 0.0f, -1.0f), 10.0f, 15.0f, { 1.0f, 0.95f, 0.8f }, 1.5f, Attenuation{ 1.0f, 0.09f, 0.032f });
	flashlight->setEnabled(false);
	if (camera) {
		update(camera);
	}
}

void Scene::toggleFlashlight()
{
	if (!flashlight) {
		printf("This scene has no flashlight, try the night forest (key 4).\n");
		return;
	}
	flashlight->setEnabled(!flashlight->isEnabled());
	printf("Flashlight %s\n", flashlight->isEnabled() ? "on" : "off");
}

void Scene::cycleFlashlightEdge()
{
	if (!flashlight) {
		printf("This scene has no flashlight, try the night forest (key 4).\n");
		return;
	}
	switch (flashlight->getEdge()) {
	case SpotEdge::SHARP:
		flashlight->setEdge(SpotEdge::LINEAR);
		printf("Flashlight edge: LINEAR (clamp((dotLF - alpha) / (beta - alpha), 0, 1))\n");
		break;
	case SpotEdge::LINEAR:
		flashlight->setEdge(SpotEdge::SMOOTH);
		printf("Flashlight edge: SMOOTH (smoothstep(alpha, beta, dotLF))\n");
		break;
	case SpotEdge::SMOOTH:
		flashlight->setEdge(SpotEdge::SHARP);
		printf("Flashlight edge: SHARP (dotLF < cutOff means dark)\n");
		break;
	}
}

DrawableObject& Scene::addLightMarker(const PointLight& light, float size)
{
	return add(Mesh::SPHERE, Shading::CONSTANT)
		.transform(new TransformFollowLight(&light))
		.scale(size)
		.color(light.getColor());
}

void Scene::setCameraStart(const glm::vec3& position)
{
	setCameraStart(position, position + glm::vec3(0.0f, 0.0f, -1.0f));
}

void Scene::setCameraStart(const glm::vec3& position, const glm::vec3& target)
{
	const glm::vec3 direction = glm::normalize(target - position);
	cameraStart.position = position;
	cameraStart.yaw = glm::degrees(std::atan2(direction.z, direction.x));
	cameraStart.pitch = glm::degrees(std::asin(direction.y));
}

float Scene::random(float min, float max)
{
	const float zeroToOne = static_cast<float>(std::rand()) / static_cast<float>(RAND_MAX);
	return min + zeroToOne * (max - min);
}

void Scene::addSkybox(const std::string& cubemapFolder)
{
	delete skybox;
	skybox = new SkyboxObject(ShaderFactory::create(Shading::SKYBOX), ModelFactory::create(Mesh::SKYBOX), new CubemapTexture(cubemapFolder));
}
