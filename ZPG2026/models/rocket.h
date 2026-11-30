/**
 * @file rocket.h
 *
 * @author SKL0067
 **/
#pragma once

#include <vector>
#include <cmath>
#include <glm/glm.hpp>

inline void rocketVertex(std::vector<float>& v, const glm::vec3& p, const glm::vec3& n, const glm::vec3& c)
{
	v.push_back(p.x); v.push_back(p.y); v.push_back(p.z);
	v.push_back(n.x); v.push_back(n.y); v.push_back(n.z);
	v.push_back(c.x); v.push_back(c.y); v.push_back(c.z);
}

inline glm::vec3 rocketRadial(float angle)
{
	return glm::vec3(std::cos(angle), 0.0f, std::sin(angle));
}

inline void rocketRing(std::vector<float>& v, float r0, float y0, float r1, float y1, int segments, const glm::vec3& color)
{
	const glm::vec2 profileNormal = glm::normalize(glm::vec2(y1 - y0, r0 - r1));
	const float step = 2.0f * 3.14159265f / static_cast<float>(segments);

	for (int i = 0; i < segments; i++) {
		const glm::vec3 d0 = rocketRadial(step * i);
		const glm::vec3 d1 = rocketRadial(step * (i + 1));
		const glm::vec3 n0 = glm::normalize(d0 * profileNormal.x + glm::vec3(0.0f, profileNormal.y, 0.0f));
		const glm::vec3 n1 = glm::normalize(d1 * profileNormal.x + glm::vec3(0.0f, profileNormal.y, 0.0f));

		const glm::vec3 p00 = d0 * r0 + glm::vec3(0.0f, y0, 0.0f);
		const glm::vec3 p01 = d1 * r0 + glm::vec3(0.0f, y0, 0.0f);
		const glm::vec3 p10 = d0 * r1 + glm::vec3(0.0f, y1, 0.0f);
		const glm::vec3 p11 = d1 * r1 + glm::vec3(0.0f, y1, 0.0f);

		rocketVertex(v, p00, n0, color); rocketVertex(v, p10, n0, color); rocketVertex(v, p11, n1, color);
		rocketVertex(v, p00, n0, color); rocketVertex(v, p11, n1, color); rocketVertex(v, p01, n1, color);
	}
}

inline void rocketFin(std::vector<float>& v, float angle, const glm::vec3& color)
{
	const glm::vec3 d = rocketRadial(angle);
	const glm::vec3 side = glm::vec3(-std::sin(angle), 0.0f, std::cos(angle));
	const glm::vec2 profile[4] = { {0.19f, -0.10f}, {0.42f, -0.50f}, {0.42f, -0.72f}, {0.19f, -0.50f} };

	for (int sideIndex = 0; sideIndex < 2; sideIndex++) {
		const float s = sideIndex == 0 ? 1.0f : -1.0f;
		const glm::vec3 offset = side * (0.01f * s);
		const glm::vec3 n = side * s;
		glm::vec3 p[4];
		for (int i = 0; i < 4; i++) {
			p[i] = d * profile[i].x + glm::vec3(0.0f, profile[i].y, 0.0f) + offset;
		}
		rocketVertex(v, p[0], n, color); rocketVertex(v, p[1], n, color); rocketVertex(v, p[2], n, color);
		rocketVertex(v, p[0], n, color); rocketVertex(v, p[2], n, color); rocketVertex(v, p[3], n, color);
	}
}

inline std::vector<float> generateRocketVertices(int segments = 32)
{
	const glm::vec3 white(0.92f, 0.92f, 0.95f);
	const glm::vec3 red(0.85f, 0.12f, 0.10f);
	const glm::vec3 grey(0.35f, 0.35f, 0.38f);
	const glm::vec3 window(0.20f, 0.55f, 0.90f);

	std::vector<float> v;
	rocketRing(v, 0.00f, -0.62f, 0.14f, -0.62f, segments, grey);
	rocketRing(v, 0.14f, -0.62f, 0.20f, -0.50f, segments, grey);
	rocketRing(v, 0.20f, -0.50f, 0.20f, 0.10f, segments, white);
	rocketRing(v, 0.20f, 0.10f, 0.20f, 0.18f, segments, window);
	rocketRing(v, 0.20f, 0.18f, 0.20f, 0.45f, segments, white);
	rocketRing(v, 0.20f, 0.45f, 0.00f, 0.90f, segments, red);

	for (int i = 0; i < 4; i++) {
		rocketFin(v, 3.14159265f * 0.25f + i * 3.14159265f * 0.5f, red);
	}
	return v;
}
