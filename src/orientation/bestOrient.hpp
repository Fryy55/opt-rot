#pragma once

#include "OrientConfig.hpp"

#include <Eigen/Dense>


struct CandidateResult {
    Eigen::Vector3f upVector;
    float rawOverhangArea = 0.0f;
    float rawHeight = 0.0f;
    float rawContactArea = 0.0f;
    float finalScore = 0.0f;
};


[[nodiscard]] CandidateResult bestOrient(OrientConfig const& config);