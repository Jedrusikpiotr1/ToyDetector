#pragma once
#include <cmath>

namespace td {

/// Wektor 3D (podwójna precyzja). Jednostki zależą od kontekstu (m, GeV/c, ...).
struct Vec3 {
    double x = 0.0;
    double y = 0.0;
    double z = 0.0;

    constexpr Vec3() = default;
    constexpr Vec3(double x_, double y_, double z_) : x(x_), y(y_), z(z_) {}

    constexpr Vec3 operator+(const Vec3& o) const { return {x + o.x, y + o.y, z + o.z}; }
    constexpr Vec3 operator-(const Vec3& o) const { return {x - o.x, y - o.y, z - o.z}; }
    constexpr Vec3 operator-() const { return {-x, -y, -z}; }
    constexpr Vec3 operator*(double s) const { return {x * s, y * s, z * s}; }
    constexpr Vec3 operator/(double s) const { return {x / s, y / s, z / s}; }

    constexpr bool operator==(const Vec3& o) const { return x == o.x && y == o.y && z == o.z; }

    /// Iloczyn skalarny.
    constexpr double dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }

    /// Iloczyn wektorowy.
    constexpr Vec3 cross(const Vec3& o) const {
        return {y * o.z - z * o.y, z * o.x - x * o.z, x * o.y - y * o.x};
    }

    constexpr double norm2() const { return dot(*this); }
    double norm() const { return std::sqrt(norm2()); }

    /// Długość rzutu na płaszczyznę xy.
    double perp() const { return std::hypot(x, y); }

    /// Wektor jednostkowy (dla wektora zerowego zwraca zero).
    Vec3 normalized() const {
        const double n = norm();
        return n > 0.0 ? *this / n : Vec3{};
    }
};

constexpr Vec3 operator*(double s, const Vec3& v) { return v * s; }

}  // namespace td
