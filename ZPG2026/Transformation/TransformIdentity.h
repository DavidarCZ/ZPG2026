/**
 * @file TransformIdentity.h
 *
 * @author SKL0067
 **/
#pragma once
#include "Transform.h"

class TransformIdentity : public Transform {
public:
	glm::mat4 getMatrix() const override {
		return glm::mat4(1.0f);
	}
};
