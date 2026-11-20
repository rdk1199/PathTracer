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
};

static_assert(sizeof(Triangle) == 18 * sizeof(float));

