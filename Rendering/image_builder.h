#pragma once

#include "camera.h"
#include "image.h"

#include <rand_engine.h>
#include <ray.h>
#include <scene.h>


class ImageBuilder
{
public:
    static void basic_build_image(Image& image,
                           const Camera& camera, 
                           Color (&accumulator)(const Ray&, const Scene&, RandEngine&, float), 
                           const Scene& scene, 
                           RandEngine& rand_engine,
                           float stop_prob)
    {
        for(size_t i = 0; i < image.get_width(); i++)
        {
            for(size_t j = 0; j < image.get_height(); j++)
            {
                Ray ray = camera.get_camera_ray(i, j);
                image.set_color(i, j, accumulator(ray, scene, rand_engine, stop_prob));
            }
        }
    }
};