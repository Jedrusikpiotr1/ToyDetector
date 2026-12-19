#pragma once
#include <cstdint>
#include <random>

#include "toydetector/particle.hpp"

namespace td {

/// Parametry generatora cząstek.
struct GeneratorConfig {
    double pt_min = 0.5;      ///< minimalny pęd poprzeczny [GeV/c]
    double pt_max = 10.0;     ///< maksymalny pęd poprzeczny [GeV/c]
    double eta_max = 1.5;     ///< zakres pseudorapidity: [-eta_max, eta_max]
    double mass = 0.1396;     ///< masa generowanych cząstek [GeV]
    double vertex_sigma = 0.0;   ///< rozmycie wierzchołka w xy [m] (0 = punkt (0,0,0))
    double vertex_sigma_z = 0.0; ///< rozmycie wierzchołka wzdłuż z [m]
};

/// Generator Monte Carlo cząstek naładowanych. Wynik zależy tylko od ziarna,
/// więc symulacje są powtarzalne.
class ParticleGenerator {
public:
    /// Rzuca std::invalid_argument dla niepoprawnej konfiguracji.
    explicit ParticleGenerator(GeneratorConfig cfg = {}, std::uint64_t seed = 12345);

    /// Losuje jedną cząstkę: pt jednostajnie z [pt_min, pt_max], phi z [0, 2pi),
    /// eta z [-eta_max, eta_max], ładunek +-1 z równym prawdopodobieństwem.
    Particle generate();

    const GeneratorConfig& config() const { return cfg_; }

private:
    GeneratorConfig cfg_;
    std::mt19937_64 rng_;
};

}  // namespace td
