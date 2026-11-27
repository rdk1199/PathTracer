#pragma once

#include <algorithm>
#include <cmath>
#include <string>

struct Vector3
{
    float x;
    float y;
    float z;

    inline float sq_mag() const {return x*x + y*y + z*z;}
    inline float magnitude() const {return std::sqrt(sq_mag());}
    
    // Normalize this vector
    inline void normalize();

    //Returns a unit vector in the same direction as this vector
    [[nodiscard]] Vector3 normalized() const;

    inline static float dot(const Vector3& a, const Vector3& b)
    {
        return a.x * b.x + a.y * b.y + a.z * b.z;
    }

    inline static float positive_dot(const Vector3& a, const Vector3& b)
    {
        float dot_product = dot(a, b);
        return dot_product >= 0.0f ? dot_product : 0.0f;
    }

    inline static Vector3 cross(const Vector3& a, const Vector3& b)
    {
        return Vector3{a.y * b.z - a.z * b.y, 
                       a.z * b.x - a.x * b.z, 
                       a.x * b.y - a.y * b.x};
    }

    inline static Vector3 min(const Vector3& a, const Vector3& b)
    {
        return Vector3{std::min(a.x, b.x), std::min(a.y, b.y), std::min(a.z, b.z)};
    }

    inline static Vector3 max(const Vector3& a, const Vector3& b)
    {
        return Vector3{std::max(a.x, b.x), std::max(a.y, b.y), std::max(a.z, b.z)};
    }

    inline static float cos_angle_between(const Vector3& a, const Vector3 & b)
    {
        return dot(a.normalized(), b.normalized());
    }

    Vector3 operator-() const {
        return Vector3{-x, -y, -z};
    }

    std::string to_string() const {
        return std::to_string(x) + " " + std::to_string(y) +  " " + std::to_string(z);
    }

    inline static constexpr Vector3 up() {return Vector3{0.0f, 0.0f, 1.0f};}
    inline static constexpr Vector3 right() {return Vector3{1.0f, 0.0f, 0.0f};}
};

static_assert(sizeof(Vector3) == 3 * sizeof(float));
static_assert(alignof(Vector3) == alignof(float));

inline Vector3 operator+(const Vector3& a, const Vector3& b)
{
    return Vector3{a.x + b.x, a.y + b.y, a.z + b.z};
}

inline Vector3 operator-(const Vector3& a, const Vector3& b)
{
    return Vector3{a.x - b.x, a.y - b.y, a.z - b.z};
}

inline Vector3 operator*(float c, const Vector3& v)
{
    return Vector3{c * v.x, c * v.y, c * v.z};
}

inline Vector3 operator/(const Vector3& v, float c)
{
    return (1.0f/c) * v;
}





