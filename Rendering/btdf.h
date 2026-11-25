
#include <color.h>
#include <constants.h>
#include <material.h>
#include <vector3.h>

// simple BTDF - assume unit vectors
Color refractive_btdf(const Material& material, 
                      float new_ior, 
                      float old_ior, 
                      const Vector3& normal, 
                      const Vector3& transmit_dir)
{
    float radiance_scaling_factor = (new_ior * new_ior) / (old_ior * old_ior);
    Color transmissivity = (1.0f - material.opacity) * Color::kOnes;
    float denom = Vector3::positive_dot(-normal, transmit_dir);

    if(denom < kEpsilon)
    {
        return Color::kBlack;
    }

    return radiance_scaling_factor * transmissivity / denom;
}