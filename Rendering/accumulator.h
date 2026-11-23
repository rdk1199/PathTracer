#pragma once

#include <iostream>

#include <color.h>
#include <intersection.h>
#include <rand_engine.h>
#include <ray.h>
#include <scene.h>

class Accumulator
{
public:
    static Color accumulate(const Ray& ray, const Scene& scene, RandEngine& rand_engine)
    {
        
        HitRecord hit_record = scene.intersect_ray(ray);

        if(!hit_record.hit)
        {
            return Color::kBlack;
        }        
        
        const Material& material = (hit_record.primitive == Primitive::Triangle) ? 
                                scene.get_triangle_material(hit_record.index) : 
                                scene.get_sphere_material(hit_record.index);

        return material.base_color;
    }

private:
    static constexpr float termination_weight(float stop_prob)
    {
        return 1.0f/(1.0f - stop_prob);
    }

};





