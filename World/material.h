#pragma once

#include <color.h>


inline Color compute_fresnel(float metallic, const Color& base_color)
{
    return (1.0f - metallic) * (0.04 * Color::kOnes) + (metallic * base_color);
}

struct Material
{
    Color base_color;
    float roughness;
    float refractive_index;
    float metallic;
    float opacity;
    Color emissive;
    Color fresnel;

    Material(const Color& base_color_, float roughness_, float refractive_index_, float metallic_, float opacity_, const Color& emissive_):
        base_color(base_color_),
        roughness(roughness_),
        refractive_index(refractive_index_),
        metallic(metallic_),
        opacity(opacity_),
        emissive(emissive_),
        fresnel(compute_fresnel(metallic_, base_color_))
    {}
};

