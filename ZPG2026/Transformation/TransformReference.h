/**
 * @file TransformReference.h
 *
 * @author SKL0067
 **/
#pragma once
#include "Transform.h"

class TransformReference : public Transform {
public:
	explicit TransformReference(const Transform* target) : target(target) {}
	glm::mat4 getMatrix() const override {
		return target ? target->getMatrix() : glm::mat4(1.0f);
	}

private:
	const Transform* target;
};
