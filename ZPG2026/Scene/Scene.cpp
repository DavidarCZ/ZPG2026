/**
 * @file Scene.cpp
 *
 * @author SKL0067
 **/
#include "Scene.h"

#include "../Object/ClockDrawableObject.h"
#include "../Object/SkyboxObject.h"
#include "../Transformation/TransformFollowLight.h"
#include <cmath>

Scene::Scene(const std::string& name) : name(name)
{
}

Scene::~Scene()
{
	if (camera) {
		camera->removeObserver(this);
	}
	for (auto object : objects) {
		delete object;
	}
	for (auto light : lights) {
		delete light;
	}
	delete skybox;
}

void Scene::draw()
{
	context.lights = &lights;
	if (skybox) {
		skybox->draw(context);
	}
	for (auto object : objects) {
		object->draw(context);
	}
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
}

DrawableObject& Scene::add(Mesh mesh, Shading shading)
{
	return add(new DrawableObject(ShaderFactory::create(shading), ModelFactory::create(mesh)));
}

DrawableObject& Scene::add(DrawableObject* object)
{
	objects.push_back(object);
	return *object;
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
	return std::uniform_real_distribution<float>(min, max)(randomGenerator);
}

void Scene::addSkybox(const std::string& cubemapFolder)
{
	const std::string f = cubemapFolder + "/";
	Texture* cubemap = new Texture(std::array<std::string, 6>{ f + "posx.jpg", f + "negx.jpg", f + "posy.jpg", f + "negy.jpg", f + "posz.jpg", f + "negz.jpg" });
	delete skybox;
	skybox = new SkyboxObject(ShaderFactory::create(Shading::SKYBOX), ModelFactory::create(Mesh::SKYBOX), cubemap);
}
