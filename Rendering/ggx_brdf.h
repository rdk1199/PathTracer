#pragma once

#include <algorithm>
#include <limits>

#include "color.h"

#include <constants.h>
#include <material.h>
#include <rand_engine.h>
#include <scatter.h>
#include <transform.h>
#include <vector3.h>

class GGX_BRDF
{

public:

    static Color cook_torrance_brdf(const Vector3& view_direction, const Vector3& to_light, const Vector3& normal, const Material& material)
    {
        Vector3 unit_view = view_direction.normalized();
        Vector3 unit_light = to_light.normalized();
        Vector3 half_vector = unit_half_vector(unit_view, unit_light);
        
        Color ks = schlick_fresnel_term(material.fresnel, unit_view, half_vector);
        Color specular_term = ggx_specular(unit_view, unit_light, half_vector, normal, material.roughness, material.fresnel);

        Color kd = (1.0f - material.metallic) * (Color::kOnes - ks);
        Color diffuse_term = material.base_color * kd / kPi;

        return diffuse_term + specular_term;
    }

    static Vector3 cook_torrance_sample(const Vector3& unit_view, const Vector3& normal, float alpha_squared, RandEngine& rand_engine)
    {
        bool specular_sample = rand_engine.rand_flip(1.0 - alpha_squared);

        if(specular_sample)
        {
            //specular
            return ggx_sample_hemisphere(normal, unit_view, alpha_squared, rand_engine);
        }
        else
        {
            //diffuse
            return cos_sample_hemisphere(normal, rand_engine);
        }
    }

    static float cook_torrance_sample_prob(const Vector3& vector, const Vector3& view_dir, float alpha_squared, const Vector3 & normal)
    {
        return (1.0f - alpha_squared) * ggx_sample_prob(vector, view_dir, alpha_squared, normal) + alpha_squared * cos_sample_prob(vector, normal);
    }

private:

    static Vector3 cos_sample_hemisphere(const Vector3 & normal, RandEngine& rand_engine)
    {
        // We reject samples near the very edge of the hemisphere, so keep retrying
        while(true)
        {
            float phi = rand_engine.rand_float_in_range(0.0f, 2.0f * kPi);
            float cos_theta = std::sqrt(rand_engine.rand_0_1_float());
            float sin_theta = std::sqrt(1.0f - cos_theta * cos_theta);

            Vector3 initial_vec{std::cos(phi) * sin_theta, std::sin(phi) * sin_theta, cos_theta};
            Vector3 final_vec = tangent_to_world_space(initial_vec, normal);

            if(Vector3::dot(final_vec, normal) <= kEpsilon)
            {
                // too close to the edge - retry!
                continue;
            }
            return final_vec.normalized();
        }
    }

    static Vector3 ggx_sample_hemisphere(const Vector3& normal, const Vector3& view_dir, float alpha_squared, RandEngine& rand_engine)
    {
        // rejection sampling - keep trying until success
        while(true)
        {
            if(alpha_squared < kEpsilon)
            {
                // Low roughness - perfect reflection
                return reflect(-view_dir, normal);
            }

            float r1 = rand_engine.rand_0_1_float();
            float r2 = rand_engine.rand_0_1_float();

            float phi = 2.0 * kPi * r2;
            float radicand_denom = r1 * (alpha_squared - 1.0f) + 1.0f;

            if(radicand_denom < kEpsilon)
            {
                // reject problematic samples
                continue;
            }

            float radicand = (1.0f - r1)/radicand_denom;
            float cos_theta = std::sqrt(radicand);
            float theta = std::acos(cos_theta);
            float sin_theta = std::sin(theta);
            Vector3 initial_half_vec{std::cos(phi) * sin_theta, std::sin(phi) * sin_theta, cos_theta};

            Vector3 half_vec = tangent_to_world_space(initial_half_vec, normal);
            return reflect(-view_dir, half_vec);
        }
    }

    static float ggx_sample_prob(const Vector3& vector, const Vector3& view_dir, float alpha_squared, const Vector3& normal)
    {
        if(alpha_squared < kEpsilon)
        {
            // this was a perfect reflection
            Vector3 reflect_vec = reflect(-view_dir, normal);
            if ((reflect_vec - vector).sq_mag() < kEpsilon)
            {
                return 1.0;
            }
            else
            {
                return 0.0;
            }
        }

        Vector3 unit_view = view_dir.normalized();
        Vector3 unit_vector = vector.normalized();
        Vector3 half_vector = unit_half_vector(unit_view, unit_vector);

        float cos_theta_m = Vector3::positive_dot(normal, half_vector);
        float cos_theta_m_sq = cos_theta_m * cos_theta_m;

        float numerator = alpha_squared * cos_theta_m;
        float denom = 4.0 * Vector3::positive_dot(unit_vector, half_vector) * kPi * std::pow(((alpha_squared - 1.0) * cos_theta_m_sq + 1.0), 2.0f);

        if(denom < kEpsilon)
        {
            return std::numeric_limits<float>::max();
        }
        else
        {
            return numerator/denom;
        }
    }

    // probability that we would choose this direction with the cos sampler
    // assume unit vectors
    static float cos_sample_prob(const Vector3& direction, const Vector3& normal)
    {
        return Vector3::positive_dot(direction, normal) / kPi;
    }

    // Schlick approximation
    static Color schlick_fresnel_term(const Color& material_fresnel, const Vector3& direction, const Vector3& half_vector)
    {
        float l_dot_h = Vector3::positive_dot(direction, half_vector);
        return material_fresnel + std::powf(1.0f - l_dot_h, 5.0) * (Color::kOnes - material_fresnel);
    }

    static float ggx_normal_distribution(const Vector3& half_vector, const Vector3& normal, float alpha_squared)
    {
        float n_dot_half = Vector3::dot(half_vector, normal);
        float n_dot_half_sq = n_dot_half * n_dot_half;
        float denominator = kPi * (n_dot_half_sq * (alpha_squared - 1.0f) + 1.0f) * (n_dot_half_sq * (alpha_squared - 1.0f) + 1.0f);

        if(denominator < kEpsilon)
        {
            return 1.0;
        }

        return alpha_squared/denominator;
    }

    static float ggx_geometric_denom_term(const Vector3 & v1, const Vector3& v2, const Vector3& normal, float alpha_squared)
    {
        float normal_dot_v2 = Vector3::dot(normal, v2);
        float normal_dot_v2_sq = normal_dot_v2 * normal_dot_v2;

        return Vector3::dot(normal, v1) * std::sqrt(alpha_squared + (1.0f - alpha_squared) * normal_dot_v2_sq);
    }

    static float ggx_geometric_term(const Vector3& view_dir, const Vector3& outgoing, const Vector3& normal, float alpha_squared)
    {
        float numerator = 2.0f * Vector3::positive_dot(normal, view_dir) * Vector3::positive_dot(normal, outgoing);
        float denom = ggx_geometric_denom_term(view_dir, outgoing, normal, alpha_squared) + ggx_geometric_denom_term(outgoing, view_dir, normal, alpha_squared);

        if(denom < kEpsilon)
        {
            return 1.0;
        }

        return std::min(numerator/denom, 1.0f);
    }

    static Color ggx_specular(const Vector3& unit_view, const Vector3& unit_light, const Vector3& half_vec, const Vector3& normal, float roughness, const Color& fresnel)
    {
        float alpha_squared = roughness * roughness;
        Color fresnel_term = schlick_fresnel_term(fresnel, unit_light, half_vec);
        float geo_term = ggx_geometric_term(unit_view, unit_light, normal, alpha_squared);
        float normal_term = ggx_normal_distribution(half_vec, normal, alpha_squared);
        float n_dot_view = Vector3::positive_dot(unit_view, normal);
        float n_dot_light = Vector3::positive_dot(unit_light, normal);
        float denom = 4.0 * n_dot_view * n_dot_light;

        if(denom < kEpsilon)
        {
            return Color::kBlack;
        }

        return (geo_term * normal_term * fresnel_term) / denom;
    }

};