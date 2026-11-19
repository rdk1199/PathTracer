#include "vector3.h"

void Vector3::normalize()
{
    float mag = magnitude();
    x /= mag;
    y /= mag;
    z /= mag;
}
    
[[nodiscard]] Vector3 Vector3::normalized() const
{
    Vector3 result = (*this);
    result.normalize();
    return result;
}