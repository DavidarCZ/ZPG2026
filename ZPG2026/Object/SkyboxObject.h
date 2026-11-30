/**
 * @file SkyboxObject.h
 *
 * @author SKL0067
 **/
#pragma once

#include "DrawableObject.h"

class SkyboxObject : public DrawableObject
{
public:
	SkyboxObject(ShaderProgram* program, Model* model, Texture* cubemap)
		: DrawableObject(program, model)
	{
		this->textureValue = cubemap;
	}

	void draw(const RenderContext& context) override
	{
		glDepthMask(GL_FALSE);
		this->shaderProgram->use();
		this->shaderProgram->setUniform("viewMatrix", context.viewMatrix);
		this->shaderProgram->setUniform("projectionMatrix", context.projectionMatrix);
		this->textureValue->bind();
		this->shaderProgram->setUniform("textureUnitID", this->textureValue->getUnit());
		this->model->draw();
		this->shaderProgram->unuse();
		glDepthMask(GL_TRUE);
	}
};
