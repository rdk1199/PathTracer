#pragma once

#include <limits>

#include "vector3.h"

struct Triangle
{
    Vector3 p0;
    Vector3 p1;
    Vector3 p2;
    Vector3 e1; // = p1 - p0 : used for intersection computation
    Vector3 e2; // = p2 - p0
    Vector3 normal;
    float area; // needed for sampling

    Triangle(const Vector3& p0_, const Vector3& p1_, const Vector3& p2_):
        p0(p0_),
        p1(p1_),
        p2(p2_),
        e1(p1_ - p0_),
        e2(p2_ - p0_),
        normal(Vector3::cross(e1, e2).normalized()),
        area(0.5f * Vector3::cross(e1, e2).magnitude())
    {}

    Triangle()
    {}

    // Get a triangle that is impossible to hit
    static Triangle void_triangle()
    {
        static constexpr float max_float = std::numeric_limits<float>::max();
        static constexpr Vector3 max_vec{max_float, max_float, max_float};
        return Triangle(max_vec, max_vec, max_vec);
    }
};

static_assert(sizeof(Triangle) == 19 * sizeof(float));

struct TriangleCluster
{
    float p0_x[8];
    float p0_y[8];
    float p0_z[8];
    float e1_x[8];
    float e1_y[8];
    float e1_z[8];
    float e2_x[8];
    float e2_y[8];
    float e2_z[8];

    void set_ith_triangle(size_t i, const Triangle& tri)
    {
        p0_x[i] = tri.p0.x;
        p0_y[i] = tri.p0.y;
        p0_z[i] = tri.p0.z;
        e1_x[i] = tri.e1.x;
        e1_y[i] = tri.e1.y;
        e1_z[i] = tri.e1.z;
        e2_x[i] = tri.e2.x;
        e2_y[i] = tri.e2.y;
        e2_z[i] = tri.e2.z;
    }
};

// padding will mess up our assembly routines
static_assert(alignof(Triangle) == alignof(float));

