/**
 * @file TransformControlPoint.h
 *
 * @author SKL0067
 **/
#pragma once
#include "Transform.h"
#include "BezierSpline.h"

class TransformControlPoint : public Transform {
public:
	TransformControlPoint(const BezierSpline* spline, int index) : spline(spline), index(index) {}
	glm::mat4 getMatrix() const override {
		return glm::translate(glm::mat4(1.0f), spline->getPoint(index));
	}

private:
	const BezierSpline* spline;
	int index;
};
