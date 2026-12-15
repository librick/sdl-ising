#include "ising.h"

#include <cmath>

#include "metropolis.h"

// Energy of interaction between neighboring nodes a and b
double get_u(const NodeMap& spins, std::size_t a, std::size_t b, double J) {
    /**
     * | Dipole state | Schroeder convention | Booleans       | XOR   | Energy |
     * |--------------|----------------------|----------------|-------|--------|
     * | (up, up)     | (1, 1)               | (true, true)   | false | -J     |
     * | (down, down) | (-1, -1)             | (false, false) | false | -J     |
     * | (up, down)   | (1, -1)              | (true, false)  | true  | +J     |
     * | (down, up)   | (-1, 1)              | (false, true)  | true  | +J     |
     */
    return (spins.get(a) ^ spins.get(b) ? 1.0 : -1.0) * J;
}

// Energy change from flipping dipole i
double get_delta_u(const Graph& graph, const NodeMap& spins, std::size_t i, double J, double h) {
    double du = 0.0;
    // When dipole i flips, it changes the sign of the interactions between it and each of its adjacent nodes
    for (const Edge& e : graph.neighbors(i)) {
        du -= 2.0 * get_u(spins, i, e.to, J);
    }
    du += 2.0 * h * (spins.get(i) ? 1.0 : -1.0);
    return du;
}

/**
 * Get the ratio of Boltzmann factors for the microstate with dipole i flipped vs. without:
 *
 *     e^(-U_flipped / kT) / e^(-U_current / kT)
 *         = e^(-(U_flipped - U_current) / kT)
 *         = e^(-delta_u / kT)
 *
 * The Boltzmann factor gives a weight which is proportional to the probability of a given microstate.
 * It follows that the ratio of weights gives the ratio of probabilities.
 * We're interested in the relative probabilities of the microstate with and without the single dipole flip.
 */
double get_boltzmann_ratio(
    const Graph& graph,
    const NodeMap& spins,
    double J,
    double h,
    const double k,
    const double temperature,
    std::size_t i
) {
    return std::exp(-get_delta_u(graph, spins, i, J, h) / (k * temperature));
}

// Pick a random dipole and flip it if accepted
void ising_step(
    const Graph& graph,
    NodeMap& spins,
    double J,
    double h,
    const double k,
    const double temperature,
    std::mt19937& rng
) {
    std::uniform_int_distribution<std::size_t> pick(0, graph.size() - 1);
    const std::size_t i = pick(rng);
    if (metropolis_accept(get_boltzmann_ratio(graph, spins, J, h, k, temperature, i), rng)) {
        spins.set(i, !spins.get(i));
    }
}

void ising_run(
    const Graph& graph,
    NodeMap& spins,
    double J,
    double h,
    const double k,
    const double temperature,
    std::mt19937& rng,
    std::size_t sweeps
) {
    const std::size_t steps = sweeps * graph.size();
    for (std::size_t s = 0; s < steps; s++) {
        ising_step(graph, spins, J, h, k, temperature, rng);
    }
}
