#pragma once
#include <cmath>

#include "toydetector/vec3.hpp"

namespace td {

/// Cząstka naładowana. Jednostki: pozycja [m], pęd [GeV/c], masa [GeV].
struct Particle {
    int charge = 1;       ///< ładunek w jednostkach e (+1 lub -1)
    double mass = 0.1396; ///< masa [GeV] (domyślnie pion naładowany)
    Vec3 position;        ///< punkt startu [m]
    Vec3 momentum;        ///< pęd [GeV/c]

    double p() const { return momentum.norm(); }
    double pt() const { return momentum.perp(); }
    double pz() const { return momentum.z; }

    /// Kąt azymutalny w płaszczyźnie xy [rad].
    double phi() const { return std::atan2(momentum.y, momentum.x); }

    /// Pseudorapidity eta = asinh(pz / pt). Wymaga pt > 0.
    double eta() const { return std::asinh(momentum.z / pt()); }

    /// Energia całkowita E = sqrt(p^2 + m^2) [GeV].
    double energy() const { return std::sqrt(p() * p() + mass * mass); }

    /// Prędkość względna beta = p / E.
    double beta() const { return p() / energy(); }
};

}  // namespace td
