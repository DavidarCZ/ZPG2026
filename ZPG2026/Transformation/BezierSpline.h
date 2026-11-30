/**
 * @file BezierSpline.h
 *
 * @author SKL0067
 **/
#pragma once
#include <glm/glm.hpp>
#include <vector>

class BezierSpline {
public:
	BezierSpline(const std::vector<glm::vec3>& points) : points(points) {}

	int getSegmentCount() const { return (static_cast<int>(points.size()) - 1) / 3; }
	int getPointCount() const { return static_cast<int>(points.size()); }
	const glm::vec3& getPoint(int index) const { return points[index]; }
	void setPoint(int index, const glm::vec3& position) { points[index] = position; }
	bool isClosed() const { return points.front() == points.back(); }

	glm::vec3 point(float u) const {
		int segment;
		float t;
		locate(u, segment, t);
		const glm::vec4 parameters = glm::vec4(t * t * t, t * t, t, 1.0f);
		return parameters * A() * glm::transpose(B(segment));
	}

	glm::vec3 tangent(float u) const {
		int segment;
		float t;
		locate(u, segment, t);
		const glm::vec4 derivedParameters = glm::vec4(3.0f * t * t, 2.0f * t, 1.0f, 0.0f);
		return derivedParameters * A() * glm::transpose(B(segment));
	}

private:
	glm::mat4 A() const {
		return glm::mat4(
			glm::vec4(-1.0f, 3.0f, -3.0f, 1.0f),
			glm::vec4(3.0f, -6.0f, 3.0f, 0.0f),
			glm::vec4(-3.0f, 3.0f, 0.0f, 0.0f),
			glm::vec4(1.0f, 0.0f, 0.0f, 0.0f));
	}

	glm::mat4x3 B(int segment) const {
		const int first = 3 * segment;
		return glm::mat4x3(points[first], points[first + 1], points[first + 2], points[first + 3]);
	}

	void locate(float u, int& segment, float& t) const {
		const int segmentCount = getSegmentCount();
		const float scaled = glm::clamp(u, 0.0f, 1.0f) * segmentCount;
		segment = static_cast<int>(scaled);
		if (segment >= segmentCount) {
			segment = segmentCount - 1;
		}
		t = scaled - segment;
	}

	std::vector<glm::vec3> points;
};
