/**
 * @file ModelFactory.cpp
 *
 * @author SKL0067
 **/
#include "ModelFactory.h"

#include "../models/triangle.h"
#include "../models/rectangle.h"
#include "../models/plain.h"
#include "../models/sphere.h"
#include "../models/suzi_flat.h"
#include "../models/suzi_smooth.h"
#include "../models/tree.h"
#include "../models/bushes.h"
#include "../models/gift.h"
#include "../models/login.h"
#include "../models/clock.h"
#include "../models/sun.h"
#include "../models/earth.h"
#include "../models/moon.h"
#include "../models/rocket.h"
#include "../models/plain_textured.h"

#include <assimp/cimport.h>
#include <assimp/postprocess.h>
#include <assimp/scene.h>
#include <stdexcept>
#include <vector>

Model* ModelFactory::create(Mesh mesh)
{
	switch (mesh) {
	case Mesh::TRIANGLE:	return new Model(triangle, sizeof(triangle) / sizeof(float), VertexLayout::POSITION_NORMAL);
	case Mesh::RECTANGLE:	return new Model(rectangle, sizeof(rectangle) / sizeof(float), VertexLayout::POSITION_NORMAL);
	case Mesh::PLAIN:		return new Model(plain, sizeof(plain) / sizeof(float), VertexLayout::POSITION_NORMAL);
	case Mesh::SPHERE:		return new Model(sphere, sizeof(sphere) / sizeof(float), VertexLayout::POSITION_NORMAL);
	case Mesh::SUZI_FLAT:	return new Model(suziFlat, sizeof(suziFlat) / sizeof(float), VertexLayout::POSITION_NORMAL);
	case Mesh::SUZI_SMOOTH:	return new Model(suziSmooth, sizeof(suziSmooth) / sizeof(float), VertexLayout::POSITION_NORMAL);
	case Mesh::TREE:		return new Model(tree, sizeof(tree) / sizeof(float), VertexLayout::POSITION_NORMAL);
	case Mesh::BUSHES:		return new Model(bushes, sizeof(bushes) / sizeof(float), VertexLayout::POSITION_NORMAL);
	case Mesh::GIFT:		return new Model(gift, sizeof(gift) / sizeof(float), VertexLayout::POSITION_NORMAL);
	case Mesh::LOGIN:		return new Model(login, sizeof(login) / sizeof(float), VertexLayout::POSITION_NORMAL);
	case Mesh::CLOCK:		return new Model(clockModel, sizeof(clockModel) / sizeof(float), VertexLayout::POSITION_NORMAL_COLOR);
	case Mesh::SUN:			return new Model(sun, sizeof(sun) / sizeof(float), VertexLayout::POSITION_COLOR_NORMAL);
	case Mesh::EARTH:		return new Model(earth, sizeof(earth) / sizeof(float), VertexLayout::POSITION_COLOR_NORMAL);
	case Mesh::MOON:		return new Model(moon, sizeof(moon) / sizeof(float), VertexLayout::POSITION_COLOR_NORMAL);
	case Mesh::ROCKET: {
		const std::vector<float> vertices = generateRocketVertices();
		return new Model(vertices.data(), vertices.size(), VertexLayout::POSITION_NORMAL_COLOR);
	}
	case Mesh::PLAIN_TEXTURED:	return new Model(plainTextured, sizeof(plainTextured) / sizeof(float), VertexLayout::POSITION_NORMAL_UV);
	case Mesh::SHREK:			return load("models/shrek.obj");
	case Mesh::FIONA:			return load("models/fiona.obj");
	case Mesh::TOILET:			return load("models/toiled.obj");
	case Mesh::SKYBOX:			return load("models/skybox.obj");
	case Mesh::WHITEBOARD:		return load("models/Whiteboard.obj");
	case Mesh::ROOM:			return load("models/EB408.obj");
	case Mesh::DOOR:			return load("models/Door.obj");
	case Mesh::WALL:			return load("models/zed.obj");
	}
	return nullptr;
}

Model* ModelFactory::load(const std::string& file)
{
	const aiScene* scene = aiImportFile(file.c_str(), aiProcess_Triangulate | aiProcess_GenSmoothNormals);
	if (!scene) {
		throw std::runtime_error("Unable to load model " + file + ": " + aiGetErrorString());
	}

	std::vector<float> vertices;
	for (unsigned int m = 0; m < scene->mNumMeshes; m++) {
		const aiMesh* mesh = scene->mMeshes[m];
		for (unsigned int f = 0; f < mesh->mNumFaces; f++) {
			const aiFace& face = mesh->mFaces[f];
			for (unsigned int k = 0; k < face.mNumIndices; k++) {
				const unsigned int i = face.mIndices[k];
				const aiVector3D& p = mesh->mVertices[i];
				const aiVector3D n = mesh->HasNormals() ? mesh->mNormals[i] : aiVector3D(0.0f, 1.0f, 0.0f);
				const aiVector3D uv = mesh->HasTextureCoords(0) ? mesh->mTextureCoords[0][i] : aiVector3D(0.0f);
				vertices.push_back(p.x);
				vertices.push_back(p.y);
				vertices.push_back(p.z);
				vertices.push_back(n.x);
				vertices.push_back(n.y);
				vertices.push_back(n.z);
				vertices.push_back(uv.x);
				vertices.push_back(uv.y);
			}
		}
	}
	aiReleaseImport(scene);

	if (vertices.empty()) {
		throw std::runtime_error("Model " + file + " contains no triangles");
	}
	return new Model(vertices.data(), vertices.size(), VertexLayout::POSITION_NORMAL_UV);
}
