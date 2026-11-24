#include <iostream>

#include "Geometry/intersection.h"
#include "Geometry/sphere.h"
#include "IO/image_writer.h"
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

    Image image(1000, 1000);

    for(size_t i = 0; i < 1000; i++)
    {
        for(size_t j = 0; j < 1000; j++)
        {
            image.set_color(i, j, purple);
        }
    }

    Camera camera(Vector3{0,0,0}, Vector3{0, 1, 0}, Vector3{0,0,1}, 1000, 1000, 0.5f, 90);

    Color red{1.0f, 0.0f, 0.0f};
    Color white{1.0f, 1.0f, 1.0f};

    Material red_material{red, 1.0, 1.0, 0.0, 1.0, Color::kBlack, Color::kBlack};
    Material light{white, 1.0, 1.0, 0.0, 1.0, 30.0f * white, Color::kBlack};

    Sphere sphere{Vector3{0.0f, 4.0f, 0.0f}, 1.0f};
    Sphere sun{Vector3{1.0, -4.0, 7.0}, 1.0f};

    std::vector<Sphere> spheres = {sphere, sun};
    std::vector<Material> materials = {red_material, light};

    std::vector<Triangle> tris = {};
    std::vector<size_t> tri_materials = {};

    std::vector<size_t> sphere_materials = {0, 1};

    Scene scene(spheres, sphere_materials, tris, tri_materials, materials);

    RandEngine rand_engine(0);


    ImageBuilder::basic_build_image(image, camera, Accumulator::accumulate, scene, rand_engine, 0.1f);

    ImageWriter::write_image_ppm("test_image", image);
    return 0;
}