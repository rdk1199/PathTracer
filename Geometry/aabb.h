#pragma once

#include <limits>

#include "triangle.h"
#include "sphere.h"
#include "vector3.h"

struct AABB
{
    Vector3 min;
    Vector3 max;

    static AABB combine(const AABB& aabb_1, const AABB& aabb_2)
    {
        return AABB{Vector3::min(aabb_1.min, aabb_2.min), Vector3::max(aabb_1.max, aabb_2.max)};
    }

    static AABB aabb_of_triangle(const Triangle& tri)
    {
        Vector3 min = Vector3::min(tri.p0, Vector3::min(tri.p1, tri.p2));
        Vector3 max = Vector3::max(tri.p0, Vector3::max(tri.p1, tri.p2));

        // Don't allow a degenerate flat bounding box
        Vector3 diff = max-min;

        if(diff.x < kEpsilon)
        {
            min.x -= kEpsilon;
            max.x += kEpsilon;
        }
        if(diff.y < kEpsilon)
        {
            min.y -= kEpsilon;
            max.y += kEpsilon;
        }
        if(diff.z < kEpsilon)
        {
            min.z -= kEpsilon;
            max.z += kEpsilon;
        }
        return AABB{min, max};
    }

    static AABB aabb_of_sphere(const Sphere& sphere)
    {
        float r = sphere.radius;
        Vector3 min = sphere.center - Vector3{r, r, r};
        Vector3 max = sphere.center + Vector3{r, r, r};
        return AABB{min,max};
    }

    // Get an AABB that's impossible to hit
    static AABB void_aabb()
    {
        float float_max = std::numeric_limits<float>::max();
        Vector3 min{float_max, float_max, float_max};
        Vector3 max{float_max, float_max, float_max};

        return AABB{min, max};
    }

    // TODO: this can be pre-computed
    float surface_area() {
        Vector3 diff = max - min;
        return 2.0 * (diff.x * diff.y + diff.x * diff.z * diff.y * diff.z);
    }
};

// Cluster of 8 AABBs in SoA format
struct AABBCluster
{
    float mins_x[8];
    float mins_y[8];
    float mins_z[8];
    float maxs_x[8];
    float maxs_y[8];
    float maxs_z[8];

    void set_ith_aabb(size_t i, const AABB& aabb)
    {
        mins_x[i] = aabb.min.x;
        mins_y[i] = aabb.min.y;
        mins_z[i] = aabb.min.z;
        maxs_x[i] = aabb.max.x;
        maxs_y[i] = aabb.max.y;
        maxs_z[i] = aabb.max.z;
    }
};

static_assert(sizeof(AABBCluster) == 8 * 6 * sizeof(float));
