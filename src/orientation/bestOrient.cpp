#include "bestOrient.hpp"

#include <numbers>
#include <algorithm>

#include "genCandidates.hpp"
#include "DataManager.hpp"


CandidateResult bestOrient(OrientConfig const& config) {
	auto dm = DataManager::get();
	auto const& meshData = dm->getMeshData();

	auto candidates = genCandidates();
	std::vector<CandidateResult> results(candidates.size());

	// overhang if normal dot up < -cos(overhang_angle)
	float overhangCos = -std::cos(config.overhangAngleDeg * std::numbers::pi_v<float> / 180.0f);

	#pragma omp parallel for schedule(dynamic)
	for (std::size_t i = 0z; i < candidates.size(); ++i) {
		Eigen::Vector3f up = candidates[i];
		CandidateResult res;
		res.upVector = up;

		float zMin = 1e30f;
		float zMax = -1e30f;
		for (auto& v : meshData.vertices) {
			float z = v.dot(up);
			if (z < zMin)
				zMin = z;
			if (z > zMax)
				zMax = z;
		}
		res.rawHeight = zMax - zMin;

		float overhangArea = 0.0f;
		float contactArea = 0.0f;

		for (auto& tri : meshData.triangles) {
			float dot = tri.normal.dot(up);

			// bed contact if all 3 vertices are within tolerance of zMin and facing down
			if (dot < -0.98f) {
				float z0 = meshData.vertices[tri.indices.x()].dot(up);
				float z1 = meshData.vertices[tri.indices.y()].dot(up);
				float z2 = meshData.vertices[tri.indices.z()].dot(up);
				if (
					(z0 - zMin) <= config.contactTolerance
					&&
					(z1 - zMin) <= config.contactTolerance
					&&
					(z2 - zMin) <= config.contactTolerance
				) {
					contactArea += tri.area;
					continue;
				}
			}

			// check overhang
			if (dot < overhangCos)
				overhangArea += tri.area * std::abs(dot); // projected horizontal area
		}

		res.rawOverhangArea = overhangArea;
		res.rawContactArea = contactArea;
		results[i] = res;
	}

	// 3. Normalize metrics across all candidates to [0, 1] (0 = best, 1 = worst)
	float maxOverhang = 1e-6f;
	float maxContact = 1e-6f;
	static constexpr float infF = std::numeric_limits<float>::infinity();
	float minH = infF;
	float maxH = -infF;

	for (auto& r : results) {
		maxOverhang = std::max(maxOverhang, r.rawOverhangArea);
		maxContact = std::max(maxContact, r.rawContactArea);
		minH = std::min(minH, r.rawHeight);
		maxH = std::max(maxH, r.rawHeight);
	}
	float hSpan = std::max(1e-6f, maxH - minH);

	for (auto& r : results) {
		float supports = r.rawOverhangArea / maxOverhang;
		float height = (r.rawHeight - minH) / hSpan;
		float contact = 1.0f - (r.rawContactArea / maxContact);

		r.finalScore = (
			config.weightSupports * supports
			+
			config.weightHeight * height
			+
			config.weightContact * contact
		);
	}

	return *std::ranges::min_element(
		results,
		[](CandidateResult const& a, CandidateResult const& b) static noexcept {
			return a.finalScore < b.finalScore;
		}
	);
}