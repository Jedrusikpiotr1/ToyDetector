#include <algorithm>
#include <catch2/catch_test_macros.hpp>

#include "toydetector/version.hpp"

TEST_CASE("version() zwraca niepusty napis w formacie x.y.z", "[version]") {
    const std::string v = td::version();
    REQUIRE_FALSE(v.empty());
    REQUIRE(std::count(v.begin(), v.end(), '.') == 2);
}
