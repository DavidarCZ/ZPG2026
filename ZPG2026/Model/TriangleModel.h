#pragma once

#include "BaseModel.h"
class TriangleModel : public BaseModel
{
	public:
		TriangleModel();
		~TriangleModel();
		void draw() override;
};

