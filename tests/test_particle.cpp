#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>

#include "toydetector/particle.hpp"

using Catch::Approx;

TEST_CASE("Particle: proton p = 1 GeV/c (przyklad z notatek)", "[particle]") {
    td::Particle p;
    p.mass = 0.938;
    p.momentum = {1.0, 0.0, 0.0};
    REQUIRE(p.p() == Approx(1.0));
    REQUIRE(p.energy() == Approx(1.3711).epsilon(1e-4));
    REQUIRE(p.beta() == Approx(0.7294).epsilon(1e-3));
}

TEST_CASE("Particle: pT, pz, eta, phi", "[particle]") {
    td::Particle p;
    p.momentum = {3.0, 4.0, 0.0};
    REQUIRE(p.pt() == Approx(5.0));
    REQUIRE(p.eta() == Approx(0.0).margin(1e-12));
    REQUIRE(p.phi() == Approx(0.9272952180));

    // dla toru nachylonego pod 30 stopni: pz/pT = tan(30 deg)
    td::Particle q;
    q.momentum = {4.330127019, 0.0, 2.5};
    REQUIRE(q.p() == Approx(5.0).epsilon(1e-6));
    REQUIRE(q.pz() / q.pt() == Approx(0.5773502692).epsilon(1e-6));
}
