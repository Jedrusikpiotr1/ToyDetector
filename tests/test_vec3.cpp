#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>

#include "toydetector/vec3.hpp"

using Catch::Approx;
using td::Vec3;

TEST_CASE("Vec3: iloczyn skalarny i wektorowy (przyklad z notatek)", "[vec3]") {
    const Vec3 a{1, 2, 3};
    const Vec3 b{4, 5, 6};
    REQUIRE(a.dot(b) == Approx(32.0));
    REQUIRE(a.cross(b) == Vec3{-3, 6, -3});
    REQUIRE(a.norm() == Approx(3.7416573868));
}

TEST_CASE("Vec3: iloczyn wektorowy jest prostopadly do obu skladnikow", "[vec3]") {
    const Vec3 a{0.3, -1.2, 2.5};
    const Vec3 b{-4.0, 0.7, 1.1};
    const Vec3 c = a.cross(b);
    REQUIRE(c.dot(a) == Approx(0.0).margin(1e-12));
    REQUIRE(c.dot(b) == Approx(0.0).margin(1e-12));
}

TEST_CASE("Vec3: antysymetria iloczynu wektorowego", "[vec3]") {
    const Vec3 a{1, 0, 0};
    const Vec3 b{0, 1, 0};
    REQUIRE(a.cross(b) == Vec3{0, 0, 1});
    REQUIRE(b.cross(a) == Vec3{0, 0, -1});
}

TEST_CASE("Vec3: arytmetyka i normalizacja", "[vec3]") {
    const Vec3 a{3, 4, 0};
    REQUIRE(a.perp() == Approx(5.0));
    REQUIRE(a.normalized().norm() == Approx(1.0));
    REQUIRE((a + Vec3{1, 1, 1}) == Vec3{4, 5, 1});
    REQUIRE((a - a) == Vec3{});
    REQUIRE((2.0 * a) == Vec3{6, 8, 0});
    REQUIRE(Vec3{}.normalized() == Vec3{});
}
