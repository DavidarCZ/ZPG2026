/**
 * @file InstancedObject.h
 *
 * @author SKL0067
 **/
#pragma once

#include "DrawableObject.h"

class InstancedObject : public DrawableObject
{
public:
	InstancedObject(ShaderProgram* program, Model* model, const std::vector<glm::mat4>& instanceMatrices)
		: DrawableObject(program, model)
	{
		this->model->setInstanceMatrices(instanceMatrices);
	}

protected:
	void drawModel() override
	{
		this->model->drawInstanced();
	}
};
