#include <catch2/catch_test_macros.hpp>
#include <stdexcept>

#include "toydetector/detector.hpp"

TEST_CASE("Detector: geometria domyslna", "[detector]") {
    const td::Detector d = td::Detector::makeDefault();
    REQUIRE(d.layers().size() == 5);
    REQUIRE(d.bField() == 2.0);
    for (std::size_t i = 1; i < d.layers().size(); ++i) {
        REQUIRE(d.layers()[i].radius > d.layers()[i - 1].radius);
    }
}

TEST_CASE("Detector: niepoprawne dane rzucaja wyjatek", "[detector]") {
    td::Layer a;
    a.radius = 0.2;
    td::Layer b;
    b.radius = 0.1;  // malejacy promien

    REQUIRE_THROWS_AS(td::Detector({}, 2.0), std::invalid_argument);
    REQUIRE_THROWS_AS(td::Detector({a, b}, 2.0), std::invalid_argument);
    REQUIRE_THROWS_AS(td::Detector({a}, 0.0), std::invalid_argument);

    td::Layer bad_eff = a;
    bad_eff.efficiency = 1.5;
    REQUIRE_THROWS_AS(td::Detector({bad_eff}, 2.0), std::invalid_argument);
}
