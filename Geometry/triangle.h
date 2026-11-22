#pragma once

#include "vector3.h"

struct Triangle
{
    Vector3 p0;
    Vector3 p1;
    Vector3 p2;
    Vector3 e1; // = p1 - p0 : used for intersection computation
    Vector3 e2; // = p2 - p0
    Vector3 normal;

    Triangle(const Vector3& p0_, const Vector3& p1_, const Vector3& p2_):
        p0(p0_),
        p1(p1_),
        p2(p2_),
        e1(p1_ - p0_),
        e2(p2_ - p0_)
    {
        normal = Vector3::cross(e1, e2).normalized();
    }
};

static_assert(sizeof(Triangle) == 18 * sizeof(float));

