#pragma once

#include "BaseModel.h"

class Model3 : public BaseModel {
	public:
		Model3(const float* vertexes, int points);
		~Model3();
		void draw() override;
	private:
		const float* vertexes;
		int points;
};