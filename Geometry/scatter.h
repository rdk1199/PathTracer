#pragma once

#include <cmath>

#include "ray.h"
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
        return reflect(v_normalized, n);
    }
}

inline static Ray refract_ray(const Ray& ray, const Vector3& hit_point, const Vector3& normal, float new_ior)
{
    Vector3 refract_dir = refract(ray.dir, normal, ray.refractive_index, new_ior);

    bool total_internal_reflection = (Vector3::dot(refract_dir, normal) > 0);

    Vector3 new_origin_offset = total_internal_reflection ? kEpsilon * normal : -kEpsilon * normal;

    Vector3 new_origin = hit_point + new_origin_offset;

    float new_refractive_index = total_internal_reflection ? ray.refractive_index : new_ior;
    bool inside = total_internal_reflection ? ray.inside : !ray.inside; 

    return Ray(new_origin, refract_dir, new_refractive_index, inside);
}

inline static Vector3 unit_half_vector(const Vector3& v1, const Vector3& v2)
{
    return (v1 + v2).normalized();
}