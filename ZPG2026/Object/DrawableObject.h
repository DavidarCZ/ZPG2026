/**
 * @file DrawableObject.h
 *
 * @author SKL0067
 **/
#pragma once

#include "../Shader/ShaderProgram.h"
#include "../Transformation/TransformComposite.h"
#include "../Model/Model.h"
#include "../Material/Material.h"
#include "../Texture/Texture.h"
#include "../Light/PointLight.h"
#include <glm/mat4x4.hpp>
#include <vector>

struct RenderContext
{
	glm::mat4 viewMatrix = glm::mat4(1.0f);
	glm::mat4 projectionMatrix = glm::mat4(1.0f);
	glm::vec3 cameraPosition = glm::vec3(0.0f);
	const std::vector<PointLight*>* lights = nullptr;
};

class DrawableObject
{
public:
	DrawableObject(ShaderProgram* program, Model* model);
	virtual ~DrawableObject();

	virtual void draw(const RenderContext& context);

	DrawableObject& translate(const glm::vec3& offset);
	DrawableObject& rotate(float degrees, const glm::vec3& axis = glm::vec3(0.0f, 1.0f, 0.0f));
	DrawableObject& scale(const glm::vec3& factors);
	DrawableObject& scale(float factor);
	DrawableObject& spin(float degreesPerSecond, const glm::vec3& axis = glm::vec3(0.0f, 1.0f, 0.0f), float initialDegrees = 0.0f);
	DrawableObject& transform(Transform* custom);
	DrawableObject& attachTo(const DrawableObject& parent);

	DrawableObject& material(const Material& newMaterial);
	DrawableObject& color(const glm::vec3& value);
	DrawableObject& vertexColors();
	DrawableObject& treeColors(const glm::vec3& leaves);
	DrawableObject& shininess(float value);

	DrawableObject& texture(const std::string& file, float repeat = 1.0f);

	template <typename T>
	DrawableObject& uniform(const char* name, const T& value) {
		if (this->shaderProgram) {
			this->shaderProgram->setUniform(name, value);
		}
		return *this;
	}

	Material& getMaterial() { return materialValue; }
	const Transform* getTransform() const { return transforms; }

protected:
	ShaderProgram* shaderProgram;
	Model* model;
	TransformComposite* transforms;
	Material materialValue;
	Texture* textureValue = nullptr;
	float textureRepeat = 1.0f;
};
