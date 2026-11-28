#include <chrono>
#include <iostream>

#include "Geometry/intersection.h"
#include "Geometry/sphere.h"
#include "IO/image_writer.h"
#include "IO/scene_reader.h"
#include "Math/rand_engine.h"
#include "Rendering/accumulator.h"
#include "Rendering/camera.h"
#include "Rendering/color.h"
#include "Rendering/image.h"
#include "Rendering/image_builder.h"
#include "World/scene.h"
#include "World/material.h"

#include <vector>

int main()
{
    Color purple(1.0, 0.0, 1.0);

    size_t width = 1200;
    size_t height = 800;

    Image image(width, height);
    Image mt_image(width, height);

    Camera camera(Vector3{-15,-15,0}, Vector3{1, 1, -0.2}, Vector3{0,0,1}, width, height, 1.0f, 90);
    //Camera camera(Vector3{0,-2,1}, Vector3{0, 1, 0}, Vector3{0,0,1}, width, height, 1.0f, 90);

    Color red{1.0f, 0.0f, 0.0f};
    Color white{1.0f, 1.0f, 1.0f};
    Color green{0.0f, 0.65f, 0.0f};
    Color blue{0.529f, 0.808f, 0.922f};

    Material red_material(red, 1.0, 1.0, 0.0, 1.0, Color::kBlack);
    Material light(white, 1.0, 1.0, 0.0, 1.0, 50.0f * white);
    Material green_material(green, 1.0, 1.0, 0.0, 1.0, Color::kBlack);
    Material mirror(Color::kOnes, 0.0, 1.0, 1.0, 1.0, Color::kBlack);
    Material glass(Color::kOnes, 0.0, 1.4, 0.0, 0.0, Color::kBlack);

    Sphere sphere{Vector3{0.0f, 4.0f, 0.0f}, 1.0f};
    Sphere sun{Vector3{-1.0, -4.0, 10.0}, 1.0f};
    Sphere ground{Vector3{0.0f, 4.0f, -200.0f}, 199.0f};
    Sphere mirror_sphere{Vector3{2.0f, 4.0f, 0.0f}, 1.0f};
    Sphere glass_sphere{Vector3{-2.0f, 4.0f, 0.0f}, 1.0f};


    std::vector<Sphere> spheres = {sphere, sun, ground, mirror_sphere, glass_sphere};
    std::vector<Material> materials = {red_material, light, green_material, mirror, glass};


    Triangle tri {Vector3{-1.0, 2.0, 0.0}, Vector3{1.0, 2.0, 0.0}, Vector3{0.0, 2.0, 1.0}};

    std::vector<Triangle> tris = {tri};
    std::vector<size_t> tri_materials = {0};

    std::vector<size_t> sphere_materials = {0, 1, 2, 3, 4};

    Scene scene(spheres, sphere_materials, tris, tri_materials, materials, blue);

    //Scene cornell_box(SceneReader::read_scene_from_files("TestFiles/GlassCornellBox.obj", "TestFiles/GlassCornellBox.mtl"));
    Scene dragon(SceneReader::read_scene_from_files("TestFiles/Dragon.obj", "TestFiles/Dragon.mtl"));

    std::cout << "Finished constructing scene" << std::endl;

    RandEngine rand_engine(2572468);

    /*
    auto single_thread_start = std::chrono::high_resolution_clock::now();
    ImageBuilder::sample_image(image, camera, Accumulator::accumulate, scene, rand_engine, 0.1f, 1000);
    auto single_thread_end = std::chrono::high_resolution_clock::now();
    auto single_thread_duration = std::chrono::duration_cast<std::chrono::seconds>(single_thread_end - single_thread_start);
    std::cout << "Single thread time (s): " << single_thread_duration.count() << std::endl;
    */  

    
    auto multithread_start = std::chrono::high_resolution_clock::now();
    ImageBuilder::mt_sample_image(mt_image, camera, Accumulator::accumulate, dragon, rand_engine, 0.1f, 100);
    auto multithread_end = std::chrono::high_resolution_clock::now();
    auto multithread_duration = std::chrono::duration_cast<std::chrono::seconds>(multithread_end - multithread_start);
    std::cout << "Multithreaded time (s): " << multithread_duration.count() << std::endl;
    

    ImageWriter::write_image_ppm("dragon", mt_image);
    return 0;
}