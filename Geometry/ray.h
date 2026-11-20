#pragma once

#include "vector3.h"

struct Ray
{
    Vector3 origin;
    Vector3 dir;
    Vector3 inv_dir; // (1/dir.x, 1/dir.y, 1/dir.z), so that we don't need to recompute this every AABB intersection
};

static_assert(sizeof(Ray) == 9 * sizeof(float));