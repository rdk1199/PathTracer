#pragma once

#include <cmath>
#include <cstdint>
#include <cstdlib>

#include "constants.h"
#include "ray.h"
#include "sphere.h"
#include "triangle.h"

#include "vector3.h"

// Assembly routines
extern "C" {
    /// @brief Check if ray intersects 8 aabbs
    /// @param ray ray in the form origin, direction, inv_direction, 3 floats each
    /// @param aabb_mins mins of the 8 aabbs (24 floats total as mins_x, mins_y, mins_z)
    /// @param aabb_maxs maxs of the 8 aabbs (24 floats total as maxs_x, maxs_y, maxs_z)
    /// @return bitmask -> bit is set iff that box is a hit (in order lsb to msb)
    uint8_t ray_intersects_aabbs(float* ray, float* aabb_mins, float* aabb_maxs);

    /// Check if ray intersects 8 triangles
    /// returns bitmask -> bit is set iff that triangle is hit (in order lsb to msb)
    /// Also puts t values in t array
    uint8_t ray_intersects_triangles(const float* ray, const float* tris, float epsilon, float t[8]);
}

// scalar ray-triangle intersection implementation for now
// Returns true if it's a hit, sets t as hit point (so hit point = origin + t * direction)
inline bool ray_intersects_triangle(const Ray& ray, const Triangle& triangle, float& t)
{
    Vector3 ray_cross_edge2 = Vector3::cross(ray.dir, triangle.e2);
    float det = Vector3::dot(triangle.e1, ray_cross_edge2);

    if(std::fabs(det) < kEpsilon)
    {
        return false;
    }

    float inv_det = 1.0f/det;

    Vector3 s = ray.origin - triangle.p0;
    float u = inv_det * (Vector3::dot(s, ray_cross_edge2));

    if(u < -kEpsilon || (u - 1.0f) > kEpsilon)
    {
        return false;
    }

    Vector3 s_cross_e1 = Vector3::cross(s, triangle.e1);
    float v = inv_det * Vector3::dot(ray.dir, s_cross_e1);

    if(v < -kEpsilon || u + v - 1.0f > kEpsilon)
    {
        return false;
    }

    t = inv_det * Vector3::dot(triangle.e2, s_cross_e1);

    if(t > kEpsilon)
    {
        return true;
    }

    return false;
}

// scalar ray-sphere intersection
inline bool ray_intersects_sphere(const Ray& ray, const Sphere& sphere, float& t)
{
    float dir_sq_mag = ray.dir.sq_mag();

    if(dir_sq_mag < kEpsilon)
    {
        return false;
    }

    float r_squared = sphere.radius * sphere.radius; //TODO: This is precomputable!
    Vector3 offset = ray.origin - sphere.center;
    float offset_sq = offset.sq_mag();
    float dir_dot_offset = Vector3::dot(offset, ray.dir);
    float discriminant = dir_dot_offset * dir_dot_offset - dir_sq_mag * (offset_sq - r_squared);

    if(discriminant < 0)
    {
        return false;
    }

    float t1 = (-dir_dot_offset - std::sqrt(discriminant))/dir_sq_mag;
    float t2 = (-dir_dot_offset + std::sqrt(discriminant))/dir_sq_mag;

    if(t1 >= 0)
    {
        t = t1;
        return true;
    }

    if(t2 >= 0)
    {
        t = t2;
        return true;
    }

    return false;
}