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

    Image image(1200, 800);
    Image mt_image(1200, 800);

    Camera camera(Vector3{0,0,0}, Vector3{0, 1, 0}, Vector3{0,0,1}, 1200, 800, 0.5f, 90);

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

    std::map<std::string, Material> file_materials = SceneReader::read_mtl_file("TestFiles/GlassCornellBox.mtl");

    std::vector<Sphere> spheres = {sphere, sun, ground, mirror_sphere, glass_sphere};
    std::vector<Material> materials = {file_materials.at("Beige"), light, green_material, mirror, glass};

    std::vector<Triangle> tris = {};
    std::vector<size_t> tri_materials = {};

    std::vector<size_t> sphere_materials = {0, 1, 2, 3, 4};

    Scene scene(spheres, sphere_materials, tris, tri_materials, materials, blue);

    RandEngine rand_engine(2572468);

    /*
    auto single_thread_start = std::chrono::high_resolution_clock::now();
    ImageBuilder::sample_image(image, camera, Accumulator::accumulate, scene, rand_engine, 0.1f, 1000);
    auto single_thread_end = std::chrono::high_resolution_clock::now();
    auto single_thread_duration = std::chrono::duration_cast<std::chrono::seconds>(single_thread_end - single_thread_start);
    std::cout << "Single thread time (s): " << single_thread_duration.count() << std::endl;
    */  

    auto multithread_start = std::chrono::high_resolution_clock::now();
    ImageBuilder::mt_sample_image(mt_image, camera, Accumulator::accumulate, scene, rand_engine, 0.1f, 1000);
    auto multithread_end = std::chrono::high_resolution_clock::now();
    auto multithread_duration = std::chrono::duration_cast<std::chrono::seconds>(multithread_end - multithread_start);
    std::cout << "Multithreaded time (s): " << multithread_duration.count() << std::endl;

    ImageWriter::write_image_ppm("test_image", image);
    ImageWriter::write_image_ppm("mt_test_image", mt_image);
    return 0;
}