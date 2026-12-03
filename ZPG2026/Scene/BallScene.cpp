/**
 * @file BallScene.cpp
 *
 * @author SKL0067
 **/
#include "BallScene.h"

BallScene::BallScene() : Scene("Basics - triangle, square with a yellow vertex, ball colored by normals (cv2)")
{
}

void BallScene::build()
{
	add(Mesh::TRIANGLE, Shading::NORMALS).translate({ -0.8f, 0.2f, 0.0f }).scale(0.5f);
	add(Mesh::RECTANGLE, Shading::NORMALS).translate({ 0.8f, 0.2f, 0.0f }).scale(0.5f);
	add(Mesh::SPHERE, Shading::NORMALS).translate({ 0.0f, 0.0f, 0.0f }).scale(0.4f);

	addSignature().translate({ 0.0f, -0.8f, 0.0f }).scale(0.2f);
}
