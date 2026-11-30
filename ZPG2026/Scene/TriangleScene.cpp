/**
 * @file TriangleScene.cpp
 *
 * @author SKL0067
 **/
#include "TriangleScene.h"

TriangleScene::TriangleScene() : Scene("Triangle - T*R spins in place, R*T orbits the origin (cv2-4)")
{
}

void TriangleScene::build()
{
	const glm::vec3 offset(0.5f, 0.0f, 0.0f);
	const glm::vec3 axisZ(0.0f, 0.0f, 1.0f);

	add(Mesh::TRIANGLE, Shading::NORMALS).translate(offset).spin(45.0f, axisZ).scale(0.5f);
	add(Mesh::TRIANGLE, Shading::NORMALS).spin(45.0f, axisZ).translate(offset).scale(0.5f);

	addSignature().translate({ 0.0f, -1.0f, 0.0f }).scale(0.25f);
}
