#pragma once

#include "OrientConfig.hpp"

#include <Eigen/Dense>


struct CandidateResult {
	Eigen::Vector3f upVector;
	float rawOverhangArea = 0.f;
	float rawHeight = 0.f;
	float rawContactArea = 0.f;
	float finalScore = 0.f;
};


[[nodiscard]] CandidateResult bestOrient(OrientConfig const& config);