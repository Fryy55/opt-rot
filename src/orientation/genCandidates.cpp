#include "genCandidates.hpp"

#include "DataManager.hpp"

#include <QuickHull/QuickHull.hpp>


std::vector<Eigen::Vector3f> genCandidates() {
	std::vector<Eigen::Vector3f> candidates;
	auto dm = DataManager::get();
	auto const& meshData = dm->getMeshData();

	// standard world axes
	candidates.append_range(std::initializer_list<Eigen::Vector3f>{
		{ 0.f, 0.f, 1.f }, { 0.f, 0.f, -1.f },
		{ 0.f, 1.f, 0.f }, { 0.f, -1.f, 0.f },
		{ 1.f, 0.f, 0.f }, { -1.f, 0.f, 0.f }
	});

	// pca axes
	Eigen::Vector3f mean = Eigen::Vector3f::Zero();
	for (auto& v : meshData.vertices)
		mean += v;
	mean /= static_cast<float>(meshData.vertices.size());

	Eigen::Matrix3f cov = Eigen::Matrix3f::Zero();
	for (auto& v : meshData.vertices) {
		Eigen::Vector3f d = v - mean;
		cov += d * d.transpose();
	}
	Eigen::SelfAdjointEigenSolver<Eigen::Matrix3f> solver(cov);
	if (solver.info() == Eigen::Success) {
		for (std::uint_fast16_t i = 0u; i < 3u; ++i) {
			Eigen::Vector3f axis = solver.eigenvectors().col(i).normalized();
			candidates.push_back(axis);
			candidates.emplace_back(-axis);
		}
	}

	quickhull::QuickHull<float> qh;
	std::vector<quickhull::Vector3<float>> qhPoints;
	qhPoints.reserve(meshData.vertices.size());
	for (const auto& v : meshData.vertices) {
		qhPoints.emplace_back(v.x(), v.y(), v.z());
	}

	auto hull = qh.getConvexHull(qhPoints, true, false);
	auto& idx = hull.getIndexBuffer();
	auto& vtx = hull.getVertexBuffer();

	for (std::size_t i = 0z; i < idx.size(); i += 3z) {
		Eigen::Vector3f p0(vtx[idx[i]].x, vtx[idx[i]].y, vtx[idx[i]].z);
		Eigen::Vector3f p1(vtx[idx[i + 1z]].x, vtx[idx[i + 1z]].y, vtx[idx[i + 1z]].z);
		Eigen::Vector3f p2(vtx[idx[i + 2z]].x, vtx[idx[i + 2z]].y, vtx[idx[i + 2z]].z);

		Eigen::Vector3f n = (p1 - p0).cross(p2 - p0);
		if (n.norm() > 1e-5f) // points down, -n is the up vector
			candidates.emplace_back(-n.normalized());
	}

	// ~2 degrees - duplicates
	// cos(2 deg) ~~ 0.99939
	std::vector<Eigen::Vector3f> unique_candidates;
	for (auto& c : candidates) {
		bool duplicate = false;
		for (auto& u : unique_candidates) {
			if (c.dot(u) > 0.99939f) {
				duplicate = true;
				break;
			}
		}
		if (!duplicate)
			unique_candidates.push_back(c);
	}

	return unique_candidates;
}