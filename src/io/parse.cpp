#include "parse.hpp"

#include "DataManager.hpp"
#include "printError.hpp"

#include <assimp/Importer.hpp>
#include <assimp/postprocess.h>
#include <assimp/scene.h>
#include <fmt/format.h>


void parse() {
	auto dm = DataManager::get();

	Assimp::Importer importer{};;
	auto scene = importer.ReadFile(
		std::string{ dm->getArgs().input },
		aiProcess_Triangulate
		|
		aiProcess_JoinIdenticalVertices
		|
		aiProcess_GenNormals
		|
		aiProcess_FixInfacingNormals
		|
		aiProcess_PreTransformVertices
	);

	if (!scene || !scene->HasMeshes())
		printError(fmt::format("failed to load mesh: {}", importer.GetErrorString()));

	auto& meshData = dm->getMeshData();

	std::size_t vertexOffset = 0z;
	for (std::size_t i = 0z; i < scene->mNumMeshes; ++i) {
		auto mesh = scene->mMeshes[i];
		meshData.vertices.reserve(meshData.vertices.size() + mesh->mNumVertices);

		for (std::size_t v = 0z; v < mesh->mNumVertices; ++v)
			meshData.vertices.emplace_back(mesh->mVertices[v].x, mesh->mVertices[v].y, mesh->mVertices[v].z);

		for (std::size_t f = 0z; f < mesh->mNumFaces; ++f) {
			auto& face = mesh->mFaces[f];
			if (face.mNumIndices != 3u)
				continue;

			int i0 = vertexOffset + face.mIndices[0z];
			int i1 = vertexOffset + face.mIndices[1z];
			int i2 = vertexOffset + face.mIndices[2z];
			if (
				i0 < 0 || i1 < 0 || i2 < 0
				||
				i0 >= meshData.vertices.size()
				||
				i1 >= meshData.vertices.size()
				||
				i2 >= meshData.vertices.size()
			) continue;


			auto e1 = meshData.vertices[i1] - meshData.vertices[i0];
			auto e2 = meshData.vertices[i2] - meshData.vertices[i0];
			auto cross = e1.cross(e2);
			float area = 0.5f * cross.norm();

			if (area > 1e-8f) {
				meshData.triangles.emplace_back(
					Eigen::Vector3i{ i0, i1, i2 },
					cross.normalized(),
					area
				);
				meshData.totalArea += area;
			}
		}
		vertexOffset += mesh->mNumVertices;
	}

	return;
}