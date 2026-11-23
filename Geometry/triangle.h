#pragma once

#include "vector3.h"

struct Triangle
{
    const Vector3 p0;
    const Vector3 p1;
    const Vector3 p2;
    const Vector3 e1; // = p1 - p0 : used for intersection computation
    const Vector3 e2; // = p2 - p0
    const Vector3 normal;
    const float area; // needed for sampling

    Triangle(const Vector3& p0_, const Vector3& p1_, const Vector3& p2_):
        p0(p0_),
        p1(p1_),
        p2(p2_),
        e1(p1_ - p0_),
        e2(p2_ - p0_),
        normal(Vector3::cross(e1, e2).normalized()),
        area(0.5f * Vector3::cross(e1, e2).magnitude())
    {}
};

static_assert(sizeof(Triangle) == 19 * sizeof(float));

