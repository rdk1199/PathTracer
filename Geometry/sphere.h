#pragma once

#include "constants.h"
#include "vector3.h"

struct Sphere
{
    const Vector3 center;
    const float radius;
    const float surface_area;

    Sphere(const Vector3& center_, float radius_):
        center(center_),
        radius(radius_),
        surface_area(4.0 * kPi * radius_ * radius_ )
    {}
};