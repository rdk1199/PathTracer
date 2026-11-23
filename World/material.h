#pragma once

#include <color.h>

struct Material
{
    Color base_color;
    float roughness;
    float refractive_index;
    float metallic;
    float opacity;
    Color emissive;
    Color fresnel;
};

inline Color compute_fresnel(float metallic, const Color& base_color)
{
    return (1.0f - metallic) * (0.04 * Color::kOnes) + (metallic * base_color);
}