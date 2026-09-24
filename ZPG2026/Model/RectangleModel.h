#pragma once

#include "BaseModel.h"

class RectangleModel : public BaseModel {
public:
	RectangleModel();
	~RectangleModel();
	void draw() override;
};
