#pragma once

#include "constants.h"
#include "vector3.h"

#include <cmath>

Vector3 tangent_to_world_space(const Vector3& v, const Vector3& normal)
{
    Vector3 axis = (std::fabs(Vector3::dot(normal, Vector3::up())) < 1.0 - kEpsilon) ? Vector3::up() : Vector3::right();

    Vector3 tangent = (axis - Vector3::dot(normal, axis) * normal).normalized();
    Vector3 bitangent = Vector3::cross(tangent, normal).normalized();

    return v.x * tangent + v.y * bitangent + v.z * normal;
}