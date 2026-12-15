#pragma once

#include <cstddef>
#include <random>

#include "graph.h"
#include "node_map.h"

// Energy of interaction between neighboring nodes a and b
double get_u(const NodeMap& spins, std::size_t a, std::size_t b, double J);

// Energy change from flipping dipole i
double get_delta_u(const Graph& graph, const NodeMap& spins, std::size_t i, double J, double h);

// Ratio of Boltzmann factors for the microstate with dipole i flipped vs. without: e^(-delta_u / kT)
double get_boltzmann_ratio(
    const Graph& graph,
    const NodeMap& spins,
    double J,
    double h,
    double k,
    double temperature,
    std::size_t i
);

// One single-dipole-flip Metropolis step: pick a random dipole and flip it if accepted
void ising_step(
    const Graph& graph,
    NodeMap& spins,
    double J,
    double h,
    double k,
    double temperature,
    std::mt19937& rng
);

// Run `sweeps` Metropolis sweeps, where one sweep is one attempted flip per dipole on average
void ising_run(
    const Graph& graph,
    NodeMap& spins,
    double J,
    double h,
    double k,
    double temperature,
    std::mt19937& rng,
    std::size_t sweeps
);
