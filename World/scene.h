#pragma once

#include <cassert>
#include <vector>

#include <bvh.h>
#include <constants.h>
#include <sampling.h>
#include <sphere.h>
#include <triangle.h>

#include "material.h"

class Scene
{
public:
    Scene(const std::vector<Sphere>& spheres,
          const std::vector<size_t>& sphere_materials,
          const std::vector<Triangle>& triangles,
          const std::vector<size_t>& triangle_materials,
          const std::vector<Material>& materials,
          const Color& ambient = Color::kBlack):
        spheres_(spheres),
        sphere_materials_(sphere_materials),
        triangles_(triangles),
        triangle_materials_(triangle_materials),
        bvh_(BVH(triangles, spheres)),
        materials_(materials),
        ambient_(ambient)
    {
        for(size_t i = 0; i < triangle_materials_.size(); i++)
        {
            if(materials_[triangle_materials_[i]].emissive.sq_mag() > kEpsilon)
            {
                emissive_tri_indices_.push_back(i);
            }
        }

        for(size_t i = 0; i < sphere_materials_.size(); i++)
        {
            if(materials_[sphere_materials_[i]].emissive.sq_mag() > kEpsilon)
            {
                emissive_sphere_indices_.push_back(i);
            }
        }

        num_lights_ = emissive_tri_indices_.size() + emissive_sphere_indices_.size();
    }

    HitRecord intersect_ray(const Ray& ray) const
    {
        return BVH::ray_intersects_bvh(ray, bvh_);
    }

    size_t num_lights() const {return num_lights_;}

    const Color& ambient() const {return ambient_;}

    const std::vector<Material>& materials() const {return materials_;}
    const std::vector<size_t>& triangle_materials() const {return triangle_materials_;}
    const std::vector<size_t>& sphere_materials() const {return sphere_materials_;}

    const std::vector<Sphere>& spheres() const {return spheres_;}
    const std::vector<Triangle>& triangles() const {return triangles_;}

    const std::vector<size_t>& emissive_tri_indices() const {return emissive_tri_indices_; }
    const std::vector<size_t>& emissive_sphere_indices() const {return emissive_sphere_indices_; }

    const Material& get_triangle_material(size_t tri_index) const {return materials_[triangle_materials_[tri_index]];}
    const Material& get_sphere_material(size_t sphere_index) const {return materials_[sphere_materials_[sphere_index]];}

    const Material& get_hit_material_from_record(const HitRecord& hit_record) const
    {
        switch(hit_record.primitive)
        {
            case Primitive::Triangle:
                return get_triangle_material(hit_record.index);
            case Primitive::Sphere:
                return get_sphere_material(hit_record.index);
        }
        abort();
    }

private:
    // All spheres in the scene
    std::vector<Sphere> spheres_;
    
    // Material indices of spheres
    std::vector<size_t> sphere_materials_;

    // All triangles in the scene
    std::vector<Triangle> triangles_;

    // Material indices of triangles
    std::vector<size_t> triangle_materials_;

    // Indices in triangles_ of triangles which have emissive materials
    std::vector<size_t> emissive_tri_indices_;

    // Indices in spheres_ of spheres which have emissive materials
    std::vector<size_t> emissive_sphere_indices_;

    size_t num_lights_;

    // bvh_ containing all scene geometry
    BVH bvh_;

    // All materials in the scene
    std::vector<Material> materials_;

    Color ambient_;
};

