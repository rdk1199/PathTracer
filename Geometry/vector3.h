#include <cmath>

struct Vector3
{
    float x;
    float y;
    float z;

    inline float sq_mag() const {return x*x + y*y + z*z;}
    inline float magnitude() const {return std::sqrt(sq_mag());}
    
    // Normalize this vector
    inline void normalize();

    //Returns a unit vector in the same direction as this vector
    [[nodiscard]] inline Vector3 normalized() const;
};

static_assert(sizeof(Vector3) == 3 * sizeof(float));
static_assert(alignof(Vector3) == alignof(float));

inline Vector3 operator+(const Vector3& a, const Vector3& b)
{
    return Vector3{a.x + b.x, a.y + b.y, a.z + b.z};
}

inline Vector3 operator-(const Vector3& a, const Vector3& b)
{
    return Vector3{a.x - b.x, a.y - b.y, a.z - b.z};
}

inline Vector3 operator*(float c, const Vector3& v)
{
    return Vector3{c * v.x, c * v.y, c * v.z};
}

inline Vector3 operator/(const Vector3& v, float c)
{
    return (1.0f/c) * v;
}

inline float dot(const Vector3& a, const Vector3& b)
{
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

inline Vector3 cross(const Vector3& a, const Vector3& b)
{
    return Vector3{a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x};
}
