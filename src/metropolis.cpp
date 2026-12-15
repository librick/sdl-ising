#include "metropolis.h"

bool metropolis_accept(double ratio, std::mt19937& rng) {
    std::uniform_real_distribution<double> uniform(0.0, 1.0);
    return uniform(rng) < ratio;
}
