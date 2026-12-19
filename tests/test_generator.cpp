#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>
#include <cmath>
#include <stdexcept>

#include "toydetector/generator.hpp"

using Catch::Approx;

TEST_CASE("Generator: powtarzalnosc dla tego samego ziarna", "[generator]") {
    td::ParticleGenerator g1({}, 42);
    td::ParticleGenerator g2({}, 42);
    for (int i = 0; i < 100; ++i) {
        const td::Particle a = g1.generate();
        const td::Particle b = g2.generate();
        REQUIRE(a.momentum == b.momentum);
        REQUIRE(a.charge == b.charge);
    }
}

TEST_CASE("Generator: rozklady pT, eta, ladunku", "[generator]") {
    td::GeneratorConfig cfg;
    cfg.pt_min = 1.0;
    cfg.pt_max = 10.0;
    cfg.eta_max = 1.5;
    td::ParticleGenerator gen(cfg, 7);

    const int n = 100000;
    double sum_pt = 0.0;
    double sum_eta = 0.0;
    int positive = 0;
    for (int i = 0; i < n; ++i) {
        const td::Particle p = gen.generate();
        REQUIRE(p.pt() >= cfg.pt_min);
        REQUIRE(p.pt() <= cfg.pt_max);
        REQUIRE(std::abs(p.eta()) <= cfg.eta_max + 1e-9);
        REQUIRE(std::abs(p.charge) == 1);
        sum_pt += p.pt();
        sum_eta += p.eta();
        if (p.charge > 0) ++positive;
    }
    // pT jednostajny w [1, 10]: srednia 5.5
    REQUIRE(sum_pt / n == Approx(5.5).margin(0.05));
    // eta symetryczne wokol 0
    REQUIRE(sum_eta / n == Approx(0.0).margin(0.02));
    // po polowie czastek dodatnich i ujemnych
    REQUIRE(static_cast<double>(positive) / n == Approx(0.5).margin(0.01));
}

TEST_CASE("Generator: wierzcholek w zerze lub rozmyty", "[generator]") {
    td::ParticleGenerator point({}, 1);
    REQUIRE(point.generate().position == td::Vec3{});

    td::GeneratorConfig cfg;
    cfg.vertex_sigma = 1e-4;
    cfg.vertex_sigma_z = 5e-2;
    td::ParticleGenerator smeared(cfg, 1);
    double sum_z2 = 0.0;
    const int n = 20000;
    for (int i = 0; i < n; ++i) {
        const double z = smeared.generate().position.z;
        sum_z2 += z * z;
    }
    REQUIRE(std::sqrt(sum_z2 / n) == Approx(5e-2).epsilon(0.05));
}

TEST_CASE("Generator: niepoprawna konfiguracja rzuca wyjatek", "[generator]") {
    td::GeneratorConfig bad;
    bad.pt_min = 5.0;
    bad.pt_max = 1.0;
    REQUIRE_THROWS_AS(td::ParticleGenerator(bad), std::invalid_argument);

    td::GeneratorConfig bad2;
    bad2.pt_min = 0.0;
    REQUIRE_THROWS_AS(td::ParticleGenerator(bad2), std::invalid_argument);
}
