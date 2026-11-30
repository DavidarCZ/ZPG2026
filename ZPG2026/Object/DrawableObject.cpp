/**
 * @file DrawableObject.cpp
 *
 * @author SKL0067
 **/
#include "DrawableObject.h"

#include "../Transformation/TransformTranslation.h"
#include "../Transformation/TransformRotation.h"
#include "../Transformation/TransformScale.h"
#include "../Transformation/TransformDynamicRotation.h"
#include "../Transformation/TransformReference.h"
#include "../Utils/Constants.h"
#include <glm/gtc/type_ptr.hpp>
#include <string>

DrawableObject::DrawableObject(ShaderProgram* program, Model* model)
{
	this->shaderProgram = program;
	this->model = model;
	this->transforms = new TransformComposite();
}

DrawableObject::~DrawableObject()
{
	delete this->shaderProgram;
	delete this->transforms;
	delete this->model;
	delete this->textureValue;
}

DrawableObject& DrawableObject::translate(const glm::vec3& offset)
{
	return this->transform(new TransformTranslation(offset));
}

DrawableObject& DrawableObject::rotate(float degrees, const glm::vec3& axis)
{
	return this->transform(new TransformRotation(degrees, axis));
}

DrawableObject& DrawableObject::scale(const glm::vec3& factors)
{
	return this->transform(new TransformScale(factors));
}

DrawableObject& DrawableObject::scale(float factor)
{
	return this->transform(new TransformScale(factor));
}

DrawableObject& DrawableObject::spin(float degreesPerSecond, const glm::vec3& axis, float initialDegrees)
{
	return this->transform(new TransformDynamicRotation(degreesPerSecond, axis, initialDegrees));
}

DrawableObject& DrawableObject::transform(Transform* custom)
{
	if (custom) {
		this->transforms->add(custom);
	}
	return *this;
}

DrawableObject& DrawableObject::attachTo(const DrawableObject& parent)
{
	this->transforms->addFront(new TransformReference(parent.transforms));
	return *this;
}

DrawableObject& DrawableObject::material(const Material& newMaterial)
{
	this->materialValue = newMaterial;
	return *this;
}

DrawableObject& DrawableObject::color(const glm::vec3& value)
{
	this->materialValue.setColor(value);
	return *this;
}

DrawableObject& DrawableObject::vertexColors()
{
	this->materialValue.setColorSource(ColorSource::VERTEX_COLOR);
	return *this;
}

DrawableObject& DrawableObject::treeColors(const glm::vec3& leaves)
{
	this->materialValue.setColor(leaves).setColorSource(ColorSource::TREE_PARTS);
	return *this;
}

DrawableObject& DrawableObject::shininess(float value)
{
	this->materialValue.setShininess(value);
	return *this;
}

DrawableObject& DrawableObject::texture(const std::string& file, float repeat)
{
	delete this->textureValue;
	this->textureValue = new Texture(file);
	this->textureRepeat = repeat;
	return *this;
}

void DrawableObject::draw(const RenderContext& context)
{
	if (!this->shaderProgram || !this->model) {
		return;
	}

	const glm::mat4 modelMatrix = this->transforms->getMatrix();

	this->shaderProgram->use();
	this->shaderProgram->setUniform("modelMatrix", modelMatrix);
	this->shaderProgram->setUniform("viewMatrix", context.viewMatrix);
	this->shaderProgram->setUniform("projectionMatrix", context.projectionMatrix);

	this->shaderProgram->setUniform("normalMatrix", glm::transpose(glm::inverse(glm::mat3(modelMatrix))));
	this->shaderProgram->setUniform("cameraPosition", context.cameraPosition);

	this->materialValue.upload(*this->shaderProgram);
	if (this->textureValue) {
		this->textureValue->bind();
		this->shaderProgram->setUniform("textureUnitID", this->textureValue->getUnit());
		this->shaderProgram->setUniform("useTexture", 1);
		this->shaderProgram->setUniform("textureScale", this->textureRepeat);
	}
	if (context.lights) {
		this->uploadLights(*context.lights);
	}

	this->drawModel();
	this->shaderProgram->unuse();
}

void DrawableObject::drawModel()
{
	this->model->draw();
}

void DrawableObject::uploadLights(const std::vector<Light*>& lights)
{
	int count = 0;
	for (Light* light : lights) {
		if (!light->isEnabled() || count >= Settings::MAX_LIGHTS) {
			continue;
		}
		light->upload(*this->shaderProgram, "lights[" + std::to_string(count) + "].");
		count++;
	}
	this->shaderProgram->setUniform("lightCount", count);
}

DrawableObject& DrawableObject::uniform(const char* name, int value)
{
	if (this->shaderProgram != nullptr) {
		this->shaderProgram->setUniform(name, value);
	}
	return *this;
}
