#pragma once

#include "BaseModel.h"

class Model6 : public BaseModel {
	public:
		Model6(const float* vertexes, int points);
		~Model6();
		void draw() override;
	private:
		const float* vertexes;
		int points;
};
