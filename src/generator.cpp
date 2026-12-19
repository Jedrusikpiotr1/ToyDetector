#include "toydetector/generator.hpp"

#include <cmath>
#include <stdexcept>

namespace td {

namespace {
constexpr double kPi = 3.14159265358979323846;
}

ParticleGenerator::ParticleGenerator(GeneratorConfig cfg, std::uint64_t seed)
    : cfg_(cfg), rng_(seed) {
    if (cfg_.pt_min <= 0.0 || cfg_.pt_max <= cfg_.pt_min) {
        throw std::invalid_argument("GeneratorConfig: wymagane 0 < pt_min < pt_max");
    }
    if (cfg_.eta_max < 0.0 || cfg_.mass < 0.0 || cfg_.vertex_sigma < 0.0 ||
        cfg_.vertex_sigma_z < 0.0) {
        throw std::invalid_argument("GeneratorConfig: niefizyczne parametry");
    }
}

Particle ParticleGenerator::generate() {
    std::uniform_real_distribution<double> pt_dist(cfg_.pt_min, cfg_.pt_max);
    std::uniform_real_distribution<double> phi_dist(0.0, 2.0 * kPi);
    std::uniform_real_distribution<double> eta_dist(-cfg_.eta_max, cfg_.eta_max);
    std::bernoulli_distribution sign_dist(0.5);

    const double pt = pt_dist(rng_);
    const double phi = phi_dist(rng_);
    const double eta = (cfg_.eta_max > 0.0) ? eta_dist(rng_) : 0.0;

    Particle part;
    part.charge = sign_dist(rng_) ? +1 : -1;
    part.mass = cfg_.mass;
    part.momentum = {pt * std::cos(phi), pt * std::sin(phi), pt * std::sinh(eta)};

    if (cfg_.vertex_sigma > 0.0 || cfg_.vertex_sigma_z > 0.0) {
        std::normal_distribution<double> gauss(0.0, 1.0);
        part.position = {cfg_.vertex_sigma * gauss(rng_), cfg_.vertex_sigma * gauss(rng_),
                         cfg_.vertex_sigma_z * gauss(rng_)};
    }
    return part;
}

}  // namespace td
