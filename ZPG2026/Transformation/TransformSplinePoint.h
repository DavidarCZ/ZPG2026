/**
 * @file TransformSplinePoint.h
 *
 * @author SKL0067
 **/
#pragma once
#include "Transform.h"
#include "BezierSpline.h"

class TransformSplinePoint : public Transform {
public:
	TransformSplinePoint(const BezierSpline* spline, float u) : spline(spline), u(u) {}
	glm::mat4 getMatrix() const override {
		return glm::translate(glm::mat4(1.0f), spline->point(u));
	}

private:
	const BezierSpline* spline;
	float u;
};
