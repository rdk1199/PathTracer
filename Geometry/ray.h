#pragma once

#include <string>

#include "vector3.h"

struct Ray
{
    Vector3 origin;
    Vector3 dir;
    Vector3 inv_dir; // (1/dir.x, 1/dir.y, 1/dir.z), so that we don't need to recompute this every AABB intersection

    Ray(Vector3 origin_, Vector3 dir_):
        origin(origin_),
        dir(dir_)
    {
        inv_dir = Vector3{1.0f/dir_.x, 1.0f/dir_.y, 1.0f/dir_.z};
    }

    std::string to_string() const 
    {
        return "origin: " + origin.to_string() + "\ndirection: " + dir.to_string();  
    }
};

static_assert(sizeof(Ray) == 9 * sizeof(float));