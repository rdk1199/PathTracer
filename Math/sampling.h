#pragma once

#include <cmath>

#include <constants.h>
#include <triangle.h>
#include <sphere.h>
#include <vector3.h>

#include "rand_engine.h"

inline Vector3 uniform_sample_triangle(const Triangle& triangle, RandEngine& rand_engine)
{
    float r1 = std::sqrt(rand_engine.rand_0_1_float());
    float r2 = rand_engine.rand_0_1_float();

    if(r1 + r2 > 1.0f)
    {
        r1 = 1.0f - r1;
        r2 = 1.0f - r2;
    }

    return triangle.p0 + r1 * triangle.e1 + r2 * triangle.e2;
}

//uniformly sample in the hemisphere around dir  
inline Vector3 uniform_sample_sphere_in_direction(const Sphere& sphere, const Vector3& dir, RandEngine& rand_engine)
{
    float theta = rand_engine.rand_float_in_range(0.0, 2 * kPi);
    float z = rand_engine.rand_float_in_range(-1.0f, 1.0f);

    float sqrt_one_minus_z_sq = std::sqrt(1.0f - z * z);

    float cos_theta = std::cos(theta);
    float sin_theta = std::sin(theta);

    Vector3 unit_sample{sqrt_one_minus_z_sq * cos_theta, sqrt_one_minus_z_sq * sin_theta, z};

    if(Vector3::dot(unit_sample, dir) < 0)
    {
        unit_sample = -unit_sample;
    }

    return sphere.center + sphere.radius * unit_sample;
}


