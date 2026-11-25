#pragma once

#include <functional>
#include <thread>
#include <vector>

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

    static void sample_image(Image& image,
                           const Camera& camera, 
                           Color (&accumulator)(const Ray&, const Scene&, RandEngine&, float), 
                           const Scene& scene, 
                           RandEngine& rand_engine,
                           float stop_prob,
                           size_t num_samples)
    {
        float sample_weight = 1.0f/num_samples;

        
        for(size_t i = 0; i < image.get_width(); i++)
        {
            for(size_t j = 0; j < image.get_height(); j++)
            {
                for(size_t s = 0; s < num_samples; s++)
                {
                    Ray ray = camera.get_camera_ray(i, j);
                    Color sample = sample_weight * accumulator(ray, scene, rand_engine, stop_prob);
                    image.accum_color(sample, i, j);
                }
            }
        }
    }

    static void sample_image_rows(Image& image,
                           const Camera& camera, 
                           Color (&accumulator)(const Ray&, const Scene&, RandEngine&, float), 
                           const Scene& scene, 
                           RandEngine& rand_engine,
                           float stop_prob,
                           size_t num_samples,
                           size_t start_row,
                           size_t end_row)
    {
        float sample_weight = 1.0f/num_samples;

        
        for(size_t j = start_row; j <= end_row; j++)
        {
            for(size_t i = 0; i < image.get_width(); i++)
            {
            
                for(size_t s = 0; s < num_samples; s++)
                {
                    Ray ray = camera.get_camera_ray(i, j);
                    Color sample = sample_weight * accumulator(ray, scene, rand_engine, stop_prob);
                    image.accum_color(sample, i, j);
                }
            }
        }
    }

    static void mt_sample_image(Image& image,
                                const Camera& camera, 
                                Color (&accumulator)(const Ray&, const Scene&, RandEngine&, float), 
                                const Scene& scene, 
                                RandEngine& rand_engine,
                                float stop_prob,
                                size_t num_samples)
    {

        assert(image.get_height() > 0);
    
        size_t num_threads = std::thread::hardware_concurrency();

        std::cout << "mt_sample_image: num threads: " << num_threads << std::endl;

        size_t quotient = image.get_height() / num_threads;
        size_t remainder = image.get_height() % num_threads;

        std::vector<std::thread> threads;

        // we should probably take these as a parameter, but whatever
        std::vector<RandEngine> rand_engines;

        size_t curr_row = 0;

        for(size_t i = 0; i < num_threads; i++)
        {
            rand_engines.push_back(RandEngine(rand_engine.rand_int_in_range(-10000000, 10000000)));
        }

        for(size_t i = 0; i < num_threads; i++)
        {
            size_t num_rows = i < remainder ? (quotient + 1) : quotient;

            threads.push_back(std::thread(sample_image_rows, 
                                          std::ref(image), 
                                          std::ref(camera), 
                                          std::ref(accumulator), 
                                          std::ref(scene), 
                                          std::ref(rand_engines[i]), 
                                          stop_prob, 
                                          num_samples, 
                                          curr_row, 
                                          (curr_row + num_rows) - 1));
            curr_row += num_rows;
        }

        for(size_t i = 0; i < num_threads; i++)
        {
            threads[i].join();
        }
    }



};