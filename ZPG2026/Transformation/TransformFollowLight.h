/**
 * @file TransformFollowLight.h
 *
 * @author SKL0067
 **/
#pragma once
#include "Transform.h"
#include "../Light/PointLight.h"

class TransformFollowLight : public Transform {
public:
	explicit TransformFollowLight(const PointLight* light) : light(light) {}
	glm::mat4 getMatrix() const override {
		return glm::translate(glm::mat4(1.0f), light->getPosition());
	}

private:
	const PointLight* light;
};
