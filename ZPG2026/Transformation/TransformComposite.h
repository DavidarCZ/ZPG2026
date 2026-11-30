/**
 * @file TransformComposite.h
 *
 * @author SKL0067
 **/
#pragma once
#include "Transform.h"
#include <vector>

class TransformComposite : public Transform {
public:
	~TransformComposite() override {
		for (Transform* t : transforms) {
			delete t;
		}
		transforms.clear();
	}

	void add(Transform* t) {
		transforms.push_back(t);
	}

	void addFront(Transform* t) {
		transforms.insert(transforms.begin(), t);
	}

	glm::mat4 getMatrix() const override {
		glm::mat4 result(1.0f);
		for (Transform* t : transforms) {
			if (t) {
				result = result * t->getMatrix();
			}
		}
		return result;
	}

private:
	std::vector<Transform*> transforms;
};
