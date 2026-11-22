#pragma once

#include <vector>

#include <bvh.h>
#include <sphere.h>
#include <triangle.h>

#include "material.h"

class Scene
{

private:

    

    // All spheres in the scene
    std::vector<Sphere> spheres_;

    // All triangles in the scene
    std::vector<Triangle> triangles_;

    // bvh_ containing all scene geometry
    BVH bvh_;
    std::vector<Material> materials_;
};

