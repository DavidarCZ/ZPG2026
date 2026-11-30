/**
 * @file TrackScene.h
 *
 * @author SKL0067
 **/
#pragma once

#include "Scene.h"
#include "../Transformation/BezierSpline.h"

enum class Continuity {
	C0,
	G1,
	C1
};

struct ControlPoint
{
	BezierSpline* spline = nullptr;
	int index = 0;
	DrawableObject* marker = nullptr;
	glm::vec3 color = glm::vec3(1.0f);
};

class TrackScene : public Scene
{
public:
	TrackScene();
	~TrackScene() override;
	void build() override;
	void onClick(ClickMode mode, int objectId, const glm::vec3& worldPosition) override;
	void onKey(int key) override;
	void drawGui() override;

private:
	void addRails(const BezierSpline* spline, int count, const glm::vec3& color);
	void addControlPoints(BezierSpline* spline, int count);
	void select(int objectId);
	void moveSelected(const glm::vec3& position);
	void moveTrackPoint(int index, const glm::vec3& position);
	void applyContinuity(int masterIndex);
	void cycleContinuity();
	const char* continuityName() const;

	Material daylight;
	BezierSpline* track = nullptr;
	BezierSpline* flight = nullptr;
	DrawableObject* ground = nullptr;
	std::vector<ControlPoint> controlPoints;
	int selected = -1;
	Continuity continuity = Continuity::C1;
};
