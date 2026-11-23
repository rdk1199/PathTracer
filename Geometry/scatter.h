#pragma once

#include <cmath>

#include "vector3.h"

// reflect incoming vector v across surface normal n
// Assume unit normal
inline static Vector3 reflect(const Vector3 &v, const Vector3& n)
{
    return v - 2 * Vector3::dot(v, n) * n;
}

// refract vector v at surface with unit surface normal n
inline static Vector3 refract(const Vector3 &v, const Vector3& n, float old_ior, float new_ior)
{
    Vector3 v_normalized = v.normalized();

    float eta = old_ior/new_ior;

    float n_dot_v = Vector3::dot(v_normalized, n);

    float discriminant = 1.0f - (eta * eta) * (1.0f - (n_dot_v * n_dot_v));

    if(discriminant >= 0)
    {
        float eta_n_dot_i = eta * n_dot_v;
        Vector3 normal_component = (eta_n_dot_i + std::sqrt(discriminant)) * n;
        return eta * v_normalized - normal_component;
    }
    else
    {
        // total internal reflection
        return reflect(v, n);
    }
}

inline static Vector3 unit_half_vector(const Vector3& v1, const Vector3& v2)
{
    return (v1 + v2).normalized();
}