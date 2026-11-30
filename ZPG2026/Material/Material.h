/**
 * @file Material.h
 *
 * @author SKL0067
 **/
#pragma once

#include "../Shader/ShaderProgram.h"
#include <glm/vec3.hpp>

enum class ColorSource {
	OBJECT_COLOR = 0,
	VERTEX_COLOR = 1,
	TREE_PARTS = 2
};

class Material
{
public:
	Material(const glm::vec3& color = glm::vec3(1.0f),
		const glm::vec3& ambient = glm::vec3(0.1f),
		const glm::vec3& diffuse = glm::vec3(0.8f),
		const glm::vec3& specular = glm::vec3(0.5f),
		float shininess = 32.0f,
		ColorSource colorSource = ColorSource::OBJECT_COLOR)
		: color(color), ambient(ambient), diffuse(diffuse), specular(specular), shininess(shininess), colorSource(colorSource) {}

	const glm::vec3& getColor() const { return color; }
	const glm::vec3& getAmbient() const { return ambient; }
	const glm::vec3& getDiffuse() const { return diffuse; }
	const glm::vec3& getSpecular() const { return specular; }
	float getShininess() const { return shininess; }
	ColorSource getColorSource() const { return colorSource; }

	Material& setColor(const glm::vec3& value) { color = value; return *this; }
	Material& setAmbient(const glm::vec3& value) { ambient = value; return *this; }
	Material& setDiffuse(const glm::vec3& value) { diffuse = value; return *this; }
	Material& setSpecular(const glm::vec3& value) { specular = value; return *this; }
	Material& setShininess(float value) { shininess = value; return *this; }
	Material& setColorSource(ColorSource value) { colorSource = value; return *this; }

	void upload(ShaderProgram& program) const {
		program.setUniform("objectColor", color);
		program.setUniform("colorMode", static_cast<int>(colorSource));
		program.setUniform("material.ambient", ambient);
		program.setUniform("material.diffuse", diffuse);
		program.setUniform("material.specular", specular);
		program.setUniform("material.shininess", shininess);
	}

private:
	glm::vec3 color;
	glm::vec3 ambient;
	glm::vec3 diffuse;
	glm::vec3 specular;
	float shininess;
	ColorSource colorSource;
};
