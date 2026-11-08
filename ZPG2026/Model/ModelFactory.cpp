/**
 * @file ModelFactory.cpp
 *
 * @author SKL0067
 **/
#include "ModelFactory.h"

#include "Model.h"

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

#include <assimp/cimport.h>
#include <assimp/postprocess.h>
#include <assimp/scene.h>
#include <stdexcept>
#include <vector>

namespace {
	template <std::size_t N>
	int countVertices(const float (&vertices)[N], int floatsPerVertex)
	{
		return static_cast<int>(N) / floatsPerVertex;
	}

	// position, normal, uv
	const float texturedPlain[] = {
		1.0f, 0.0f, 1.0f,	0.0f, 1.0f, 0.0f,	0.0f, 0.0f,
		1.0f, 0.0f, -1.0f,	0.0f, 1.0f, 0.0f,	1.0f, 0.0f,
		-1.0f, 0.0f, -1.0f,	0.0f, 1.0f, 0.0f,	1.0f, 1.0f,

		-1.0f, 0.0f, 1.0f,	0.0f, 1.0f, 0.0f,	0.0f, 1.0f,
		1.0f, 0.0f, 1.0f,	0.0f, 1.0f, 0.0f,	0.0f, 0.0f,
		-1.0f, 0.0f, -1.0f,	0.0f, 1.0f, 0.0f,	1.0f, 1.0f
	};
}

Model* ModelFactory::create(Mesh mesh)
{
	switch (mesh) {
	case Mesh::TRIANGLE:	return new Model(triangle, countVertices(triangle, 6), VertexLayout::POSITION_NORMAL);
	case Mesh::RECTANGLE:	return new Model(rectangle, countVertices(rectangle, 6), VertexLayout::POSITION_NORMAL);
	case Mesh::PLAIN:		return new Model(plain, countVertices(plain, 6), VertexLayout::POSITION_NORMAL);
	case Mesh::SPHERE:		return new Model(sphere, countVertices(sphere, 6), VertexLayout::POSITION_NORMAL);
	case Mesh::SUZI_FLAT:	return new Model(suziFlat, countVertices(suziFlat, 6), VertexLayout::POSITION_NORMAL);
	case Mesh::SUZI_SMOOTH:	return new Model(suziSmooth, countVertices(suziSmooth, 6), VertexLayout::POSITION_NORMAL);
	case Mesh::TREE:		return new Model(tree, countVertices(tree, 6), VertexLayout::POSITION_NORMAL);
	case Mesh::BUSHES:		return new Model(bushes, countVertices(bushes, 6), VertexLayout::POSITION_NORMAL);
	case Mesh::GIFT:		return new Model(gift, countVertices(gift, 6), VertexLayout::POSITION_NORMAL);
	case Mesh::LOGIN:		return new Model(login, countVertices(login, 6), VertexLayout::POSITION_NORMAL);
	case Mesh::CLOCK:		return new Model(clockModel, countVertices(clockModel, 9), VertexLayout::POSITION_NORMAL_COLOR);
	case Mesh::SUN:			return new Model(sun, countVertices(sun, 9), VertexLayout::POSITION_COLOR_NORMAL);
	case Mesh::EARTH:		return new Model(earth, countVertices(earth, 9), VertexLayout::POSITION_COLOR_NORMAL);
	case Mesh::MOON:		return new Model(moon, countVertices(moon, 9), VertexLayout::POSITION_COLOR_NORMAL);
	case Mesh::ROCKET: {
		const std::vector<float> vertices = generateRocketVertices();
		return new Model(vertices.data(), static_cast<int>(vertices.size() / 9), VertexLayout::POSITION_NORMAL_COLOR);
	}
	case Mesh::PLAIN_TEXTURED:	return new Model(texturedPlain, countVertices(texturedPlain, 8), VertexLayout::POSITION_NORMAL_UV);
	case Mesh::SHREK:			return load("models/shrek.obj");
	case Mesh::FIONA:			return load("models/fiona.obj");
	case Mesh::TOILET:			return load("models/toiled.obj");
	case Mesh::SKYBOX:			return load("models/skybox.obj");
	case Mesh::WHITEBOARD:		return load("models/Whiteboard.obj");
	case Mesh::ROOM:			return load("models/EB408.obj");
	case Mesh::DOOR:			return load("models/Door.obj");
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
				vertices.insert(vertices.end(), { p.x, p.y, p.z, n.x, n.y, n.z, uv.x, uv.y });
			}
		}
	}
	aiReleaseImport(scene);

	if (vertices.empty()) {
		throw std::runtime_error("Model " + file + " contains no triangles");
	}
	return new Model(vertices.data(), static_cast<int>(vertices.size() / 8), VertexLayout::POSITION_NORMAL_UV);
}
