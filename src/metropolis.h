#pragma once

#include <random>

// Metropolis acceptance rule;
// accept a proposed move with probability min(1, ratio),
// where ratio = P(proposed) / P(current)
bool metropolis_accept(double ratio, std::mt19937& rng);
