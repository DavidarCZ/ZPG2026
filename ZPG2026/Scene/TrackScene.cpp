/**
 * @file TrackScene.cpp
 *
 * @author SKL0067
 **/
#include "TrackScene.h"

#include "../Transformation/TransformBezier.h"
#include "../Transformation/TransformSplinePoint.h"
#include "../Transformation/TransformControlPoint.h"
#include <GLFW/glfw3.h>
#include <imgui.h>
#include <cmath>
#include <cstdio>

TrackScene::TrackScene() : Scene("Track - train on a Bezier spline, C to change continuity, movable control points (cv11)")
{
}

TrackScene::~TrackScene()
{
	delete track;
	delete flight;
}

void TrackScene::build()
{
	setCameraStart({ 0.0f, 7.0f, 13.0f }, { 0.0f, -1.0f, 0.0f });
	addSkybox("textures/cubemap");
	addDirectionalLight({ -0.4f, -1.0f, -0.3f }, glm::vec3(1.0f), 0.9f);

	daylight = Material().setAmbient(glm::vec3(0.35f)).setDiffuse(glm::vec3(0.75f)).setSpecular(glm::vec3(0.2f)).setShininess(16.0f);

	ground = &add(Mesh::PLAIN_TEXTURED, Shading::PHONG).translate({ 0.0f, -1.0f, 0.0f }).scale({ 20.0f, 1.0f, 20.0f })
		.material(daylight).texture("textures/grass.png", 20.0f);

	const glm::vec3 A0(6.0f, -0.85f, 0.0f);
	const glm::vec3 A1(0.0f, -0.85f, -4.0f);
	const glm::vec3 A2(-6.0f, -0.85f, 0.0f);
	const glm::vec3 A3(0.0f, 0.4f, 4.0f);
	const glm::vec3 T0(0.0f, 0.0f, -2.5f);
	const glm::vec3 T1(-3.3f, 0.0f, 0.0f);
	const glm::vec3 T2(0.0f, 0.0f, 2.5f);
	const glm::vec3 T3(3.3f, 0.0f, 0.0f);

	std::vector<glm::vec3> trackPoints;
	trackPoints.push_back(A0);
	trackPoints.push_back(A0 + T0);
	trackPoints.push_back(A1 - T1);
	trackPoints.push_back(A1);
	trackPoints.push_back(A1 + T1);
	trackPoints.push_back(A2 - T2);
	trackPoints.push_back(A2);
	trackPoints.push_back(A2 + T2);
	trackPoints.push_back(A3 - T3);
	trackPoints.push_back(A3);
	trackPoints.push_back(A3 + T3);
	trackPoints.push_back(A0 - T0);
	trackPoints.push_back(A0);
	track = new BezierSpline(trackPoints);

	std::vector<glm::vec3> flightPoints;
	flightPoints.push_back(glm::vec3(-3.0f, 0.5f, 0.0f));
	flightPoints.push_back(glm::vec3(-1.0f, 2.5f, 0.0f));
	flightPoints.push_back(glm::vec3(1.0f, 4.5f, 0.0f));
	flightPoints.push_back(glm::vec3(3.0f, 0.5f, 0.0f));
	flight = new BezierSpline(flightPoints);

	addRails(track, 120, { 0.25f, 0.22f, 0.2f });
	addRails(flight, 30, { 0.9f, 0.5f, 0.9f });
	addControlPoints(track, track->getPointCount() - 1);
	addControlPoints(flight, flight->getPointCount());

	const glm::vec3 wagonColors[3] = { { 0.85f, 0.15f, 0.1f }, { 0.15f, 0.35f, 0.85f }, { 0.2f, 0.7f, 0.2f } };
	for (int i = 0; i < 3; i++) {
		add(Mesh::GIFT, Shading::PHONG)
			.transform(new TransformBezier(track, 24.0f, true, -0.7f * i))
			.scale({ 2.2f, 1.0f, 1.2f })
			.material(daylight).color(wagonColors[i]).shininess(32.0f);
	}

	add(Mesh::SUZI_SMOOTH, Shading::PHONG)
		.transform(new TransformBezier(flight, 4.0f))
		.rotate(90.0f)
		.scale(0.35f)
		.material(daylight).color({ 0.95f, 0.55f, 0.1f }).shininess(32.0f);

	add(Mesh::WALL, Shading::PHONG).translate({ 0.0f, -1.0f, -7.5f }).scale(0.35f).material(daylight).texture("textures/bake.png");
	add(Mesh::WALL, Shading::PHONG).translate({ -9.0f, -1.0f, 2.0f }).rotate(90.0f).scale(0.35f).material(daylight).texture("textures/bake.png");
	add(Mesh::WALL, Shading::PHONG).translate({ 9.0f, -1.0f, -2.0f }).rotate(90.0f).scale(0.35f).material(daylight).texture("textures/bake.png");

	addSignature(true).translate({ 0.0f, -0.6f, 7.0f }).scale(0.5f).material(daylight).color({ 0.9f, 0.85f, 0.7f });
}

void TrackScene::addRails(const BezierSpline* spline, int count, const glm::vec3& color)
{
	const float last = spline->isClosed() ? static_cast<float>(count) : static_cast<float>(count - 1);
	for (int i = 0; i < count; i++) {
		add(Mesh::SPHERE, Shading::CONSTANT)
			.transform(new TransformSplinePoint(spline, i / last))
			.scale(0.05f)
			.color(color);
	}
}

void TrackScene::addControlPoints(BezierSpline* spline, int count)
{
	for (int i = 0; i < count; i++) {
		ControlPoint point;
		point.spline = spline;
		point.index = i;
		if (spline == flight) {
			point.color = glm::vec3(1.0f, 0.2f, 1.0f);
		}
		else if (i % 3 == 0) {
			point.color = glm::vec3(1.0f, 0.85f, 0.1f);
		}
		else {
			point.color = glm::vec3(0.1f, 0.85f, 1.0f);
		}
		point.marker = &add(Mesh::SPHERE, Shading::CONSTANT)
			.transform(new TransformControlPoint(spline, i))
			.scale(i % 3 == 0 ? 0.15f : 0.1f)
			.color(point.color);
		controlPoints.push_back(point);
	}
}

void TrackScene::onClick(ClickMode mode, int objectId, const glm::vec3& worldPosition)
{
	if (mode == ClickMode::SELECT) {
		select(objectId);
		return;
	}
	if (selected < 0) {
		printf("Select a control point first (click mode select, key M).\n");
		return;
	}
	if (find(objectId) != ground) {
		printf("Click on the ground to move the selected control point there.\n");
		return;
	}
	const ControlPoint& point = controlPoints[selected];
	const float height = point.spline->getPoint(point.index).y;
	moveSelected(glm::vec3(worldPosition.x, height, worldPosition.z));
}

void TrackScene::onKey(int key)
{
	if (key == GLFW_KEY_C) {
		cycleContinuity();
		return;
	}
	if ((key != GLFW_KEY_Q && key != GLFW_KEY_E) || selected < 0) {
		return;
	}
	const ControlPoint& point = controlPoints[selected];
	const float step = key == GLFW_KEY_E ? 0.25f : -0.25f;
	moveSelected(point.spline->getPoint(point.index) + glm::vec3(0.0f, step, 0.0f));
}

void TrackScene::select(int objectId)
{
	DrawableObject* object = find(objectId);
	for (int i = 0; i < static_cast<int>(controlPoints.size()); i++) {
		if (controlPoints[i].marker == object) {
			if (selected >= 0) {
				controlPoints[selected].marker->color(controlPoints[selected].color);
			}
			selected = i;
			controlPoints[i].marker->color(glm::vec3(1.0f));
			printf("Selected control point %d of the %s\n", controlPoints[i].index, controlPoints[i].spline == track ? "track" : "flight");
			return;
		}
	}
	printf("Click on a control point (yellow, cyan or pink sphere).\n");
}

void TrackScene::moveSelected(const glm::vec3& position)
{
	const ControlPoint& point = controlPoints[selected];
	if (point.spline == track) {
		moveTrackPoint(point.index, position);
	}
	else {
		point.spline->setPoint(point.index, position);
	}
}

void TrackScene::moveTrackPoint(int index, const glm::vec3& position)
{
	const int last = track->getPointCount() - 1;
	if (index % 3 != 0) {
		track->setPoint(index, position);
		applyContinuity(index);
		return;
	}

	const glm::vec3 delta = position - track->getPoint(index);
	const int in = index == 0 ? last - 1 : index - 1;
	const int out = index + 1;
	track->setPoint(index, position);
	track->setPoint(in, track->getPoint(in) + delta);
	track->setPoint(out, track->getPoint(out) + delta);
	if (index == 0) {
		track->setPoint(last, position);
	}
	applyContinuity(out);
}

void TrackScene::applyContinuity(int masterIndex)
{
	if (continuity == Continuity::C0) {
		return;
	}

	const int last = track->getPointCount() - 1;
	for (int anchor = 0; anchor < last; anchor += 3) {
		const int in = anchor == 0 ? last - 1 : anchor - 1;
		const int out = anchor + 1;
		const int driver = masterIndex == in ? in : out;
		const int follower = masterIndex == in ? out : in;

		const glm::vec3 A = track->getPoint(anchor);
		const glm::vec3 direction = track->getPoint(driver) - A;
		if (glm::length(direction) < 0.001f) {
			continue;
		}

		if (continuity == Continuity::C1) {
			track->setPoint(follower, A - direction);
		}
		else {
			const float followerLength = glm::length(track->getPoint(follower) - A);
			track->setPoint(follower, A - glm::normalize(direction) * followerLength);
		}
	}
}

void TrackScene::cycleContinuity()
{
	const int last = track->getPointCount() - 1;
	if (continuity == Continuity::C1) {
		continuity = Continuity::G1;
		for (int anchor = 0; anchor < last; anchor += 3) {
			const int in = anchor == 0 ? last - 1 : anchor - 1;
			const glm::vec3 A = track->getPoint(anchor);
			track->setPoint(in, A + (track->getPoint(in) - A) * 0.4f);
		}
	}
	else if (continuity == Continuity::G1) {
		continuity = Continuity::C0;
		const float angle = glm::radians(70.0f);
		for (int anchor = 0; anchor < last; anchor += 3) {
			const int in = anchor == 0 ? last - 1 : anchor - 1;
			const glm::vec3 A = track->getPoint(anchor);
			const glm::vec3 v = track->getPoint(in) - A;
			const glm::vec3 rotated(v.x * std::cos(angle) + v.z * std::sin(angle), v.y, -v.x * std::sin(angle) + v.z * std::cos(angle));
			track->setPoint(in, A + rotated / 0.4f);
		}
	}
	else {
		continuity = Continuity::C1;
	}
	applyContinuity(-1);
	printf("Continuity: %s\n", continuityName());
}

const char* TrackScene::continuityName() const
{
	switch (continuity) {
	case Continuity::C0: return "C0 - only the joint point is shared, the track has a corner";
	case Continuity::G1: return "G1 - same tangent direction, different length, the speed jumps";
	case Continuity::C1: return "C1 - same tangent direction and length, smooth shape and speed";
	}
	return "";
}

void TrackScene::drawGui()
{
	ImGui::SetNextWindowPos(ImVec2(10.0f, 10.0f));
	ImGui::Begin("Track", nullptr, ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoInputs | ImGuiWindowFlags_AlwaysAutoResize);
	ImGui::Text("Continuity (key C): %s", continuityName());
	if (selected >= 0) {
		const ControlPoint& point = controlPoints[selected];
		const glm::vec3 position = point.spline->getPoint(point.index);
		ImGui::Text("Selected: %s point %d [%.2f, %.2f, %.2f]", point.spline == track ? "track" : "flight", point.index,
			position.x, position.y, position.z);
	}
	else {
		ImGui::Text("Selected: none");
	}
	ImGui::Text("Select mode (key M): click a control point");
	ImGui::Text("Place mode: click the ground to move it there, Q / E lower / raise it");
	ImGui::End();
}
