#pragma once

#include <iostream>

#include <color.h>
#include <constants.h>
#include <intersection.h>
#include <rand_engine.h>
#include <ray.h>
#include <scatter.h>
#include <scene.h>

#include "btdf.h"
#include "ggx_brdf.h"
#include "light_sampling.h"

class Accumulator
{
public:

    // Accumulate the light incoming to a ray
    static Color accumulate(const Ray& ray, 
                            const Scene& scene, 
                            RandEngine& rand_engine, 
                            float stop_prob)
    {
        
        if(scene.num_lights() == 0)
        {
            // no lights - return black
            return Color::kBlack;
        }        
        return recursive_accumulate(ray, scene, rand_engine, stop_prob, Color::kBlack, Color::kOnes);
    }

private:

    // Tail recursive accumulator
    static Color recursive_accumulate(const Ray& ray,
                                      const Scene& scene,
                                      RandEngine& rand_engine,
                                      float stop_prob,
                                      const Color& accum_color,
                                      const Color& multiplier)
    {
        HitRecord hit_record = scene.intersect_ray(ray);
        if(!hit_record.hit)
        {
            return accum_color + multiplier * scene.ambient();
        }        

        const Material& material = (hit_record.primitive == Primitive::Triangle) ? 
                                    scene.get_triangle_material(hit_record.index) : 
                                    scene.get_sphere_material(hit_record.index);

        Color emissive = material.emissive;
        Vector3 view_dir = -ray.dir.normalized();
        float alpha_squared = material.roughness * material.roughness;
        float opacity = material.opacity;

        bool stop = rand_engine.rand_flip(stop_prob);

        if(stop)
        {
            return accum_color + multiplier * emissive;
        }

        float term_weight = termination_weight(stop_prob);

        Vector3 new_ray_origin = hit_record.point + kEpsilon * hit_record.normal;

        Color light_sample_emissive;
        float light_sample_geo_term;
        float light_sample_prob;

        Vector3 light_sample_point = sample_light_point(scene, 
                                                        new_ray_origin, 
                                                        rand_engine,
                                                        light_sample_prob,
                                                        light_sample_geo_term,
                                                        light_sample_emissive);

        Vector3 to_light_dir = (light_sample_point - hit_record.point).normalized();
        float direct_cos_theta = Vector3::positive_dot(hit_record.normal, to_light_dir);

        float light_sample_cook_torrance_prob = (1.0f - transmit_prob(material.opacity)) * 
                                                GGX_BRDF::cook_torrance_sample_prob(to_light_dir, view_dir, alpha_squared, hit_record.normal);

        float mis_light_weight_denom = (light_sample_prob + (light_sample_cook_torrance_prob * light_sample_geo_term));

        float mis_light_weight = mis_light_weight_denom > kEpsilon ?
                                 light_sample_prob / mis_light_weight_denom :
                                 0.0f;

        Color light_cook_torrance_brdf = GGX_BRDF::cook_torrance_brdf(view_dir, to_light_dir, hit_record.normal, material);

        Color direct_contribution = (1.0/light_sample_prob) * 
                                    term_weight * 
                                    direct_cos_theta * 
                                    mis_light_weight * 
                                    light_sample_geo_term * 
                                    light_sample_emissive * 
                                    light_cook_torrance_brdf;

        Color accum_color_with_direct = accum_color + multiplier * (emissive + direct_contribution);

        float reflect_prob = 1.0 - transmit_prob(material.opacity);

        bool choose_reflect = rand_engine.rand_flip(reflect_prob);

        if(choose_reflect)
        {
            Vector3 reflect_dir = GGX_BRDF::cook_torrance_sample(view_dir, hit_record.normal, alpha_squared, rand_engine).normalized();
            Ray reflect_ray(hit_record.point + kEpsilon * hit_record.normal, reflect_dir, ray.refractive_index, ray.inside);

            float reflect_cook_torrance_sample_prob = GGX_BRDF::cook_torrance_sample_prob(reflect_dir, view_dir, alpha_squared, hit_record.normal);
            float light_sample_prob = light_prob_for_ray(reflect_ray, scene);

            float mis_brdf_sample_weight_denom = reflect_prob * reflect_cook_torrance_sample_prob + light_sample_prob;

            float mis_brdf_sample_weight = mis_brdf_sample_weight_denom > kEpsilon ?
                                           (reflect_prob * reflect_cook_torrance_sample_prob) / mis_brdf_sample_weight_denom :
                                           0.0f;

            float indirect_cos_theta = Vector3::positive_dot(reflect_dir, hit_record.normal);
            Color reflect_cook_torrance_brdf = GGX_BRDF::cook_torrance_brdf(view_dir, reflect_dir, hit_record.normal, material);

            // adjust sample probability
            reflect_cook_torrance_sample_prob = std::max(kEpsilon, reflect_cook_torrance_sample_prob);

            Color new_multiplier = (1.0/reflect_prob) * 
                                   (1.0/reflect_cook_torrance_sample_prob) * 
                                   term_weight * 
                                   indirect_cos_theta * 
                                   mis_brdf_sample_weight * 
                                   reflect_cook_torrance_brdf * 
                                   multiplier;

            return recursive_accumulate(reflect_ray, scene, rand_engine, stop_prob, accum_color_with_direct, new_multiplier);
        }
        else
        {
            float new_ior = ray.inside ? 1.0 : material.refractive_index;
            Ray refracted_ray = refract_ray(ray, hit_record.point, hit_record.normal, new_ior);
            bool total_internal_reflect = (Vector3::dot(refracted_ray.dir, hit_record.normal) > 0);


            //perfect refraction only for now, so MIS weight is 1

            float indirect_cos_theta = std::fabs(Vector3::dot(refracted_ray.dir, hit_record.normal));

            Color distribution = total_internal_reflect ? 
                                 GGX_BRDF::cook_torrance_brdf(view_dir, refracted_ray.dir, hit_record.normal, material) :
                                 refractive_btdf(material, refracted_ray.refractive_index, ray.refractive_index, hit_record.normal, refracted_ray.dir);

            Color new_multiplier = term_weight * indirect_cos_theta * distribution * multiplier / transmit_prob(material.opacity);

            return recursive_accumulate(refracted_ray, scene, rand_engine, stop_prob, accum_color_with_direct, new_multiplier);
        }
    }

    static constexpr float transmit_prob(float opacity)
    {
        return 1.0f - opacity;
    }


    static constexpr float termination_weight(float stop_prob)
    {
        return 1.0f/(1.0f - stop_prob);
    }

};





