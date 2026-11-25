#pragma once

#include <limits>

#include <scene.h>
#include <vector3.h>

float compute_geometric_term_for_light_sample(const Scene& scene, const Vector3& origin, const Vector3 & light_point, const Vector3 & light_normal)
{
    Vector3 origin_to_light = light_point - origin;
    Vector3 light_to_origin = -origin_to_light;

    Vector3 signed_light_normal = Vector3::dot(origin_to_light, light_normal) > 0 ? -light_normal : light_normal;
    float cos_angle_between = std::max(Vector3::cos_angle_between(light_to_origin, signed_light_normal), 0.0f);
    float sq_distance = origin_to_light.sq_mag();

    // the IOR/inside parameter don't matter
    Ray origin_to_light_ray(origin + kEpsilon * (origin_to_light.normalized()), origin_to_light, 1.0, false);

    HitRecord hit_record = scene.intersect_ray(origin_to_light_ray);

    if(hit_record.hit && (hit_record.point - origin).sq_mag() < (sq_distance - kEpsilon))
    {
        // Light blocked
        return 0.0f;
    }

    if(sq_distance < kEpsilon)
    {
        // near-zero denominator
        return std::numeric_limits<float>::max();
    }

    return cos_angle_between/sq_distance;
}

//Given a ray, compute the probability that the uniform light sampler would choose the point it hits
float light_prob_for_ray(const Ray& ray, const Scene& scene)
{
    HitRecord hit_record = scene.intersect_ray(ray);
    size_t num_lights = scene.num_lights();

    if(!hit_record.hit)
    {
        // Light sampler would never pick a point not on the light
        return 0.0f;
    }

    const Material& material = scene.get_hit_material_from_record(hit_record);

    if(material.emissive.sq_mag() < kEpsilon)
    {
        // Not a light
        return 0.0f;
    }

    float area = hit_record.primitive == Primitive::Triangle ?
                 scene.triangles()[hit_record.index].area :
                 scene.spheres()[hit_record.index].surface_area/2.0f;
                
    float area_prob = 1.0f/(scene.num_lights() * area);
    
    // convert from area measure to angle measure
    float sq_distance = (hit_record.point - ray.origin).sq_mag();
    Vector3 from_light_dir = (ray.origin - hit_record.point).normalized();
    float cos_light_to_origin = Vector3::positive_dot(from_light_dir, hit_record.normal);

    return (area_prob * sq_distance)/cos_light_to_origin;
}

// returns the sampled point, computes probability, geometric term, and finds emission as well
Vector3 sample_light_point(const Scene& scene, const Vector3& origin, RandEngine& rand_engine, float& light_prob, float& geo_term, Color& emissive)
{
    size_t num_lights = scene.num_lights();

    // can't sample if there's no lights!
    assert(num_lights > 0);

    size_t light_sample = static_cast<size_t>(rand_engine.rand_int_in_range(0, num_lights - 1));

    if(light_sample < scene.emissive_tri_indices().size())
    {
        size_t tri_index = scene.emissive_tri_indices()[light_sample];
        const Triangle& tri = scene.triangles()[tri_index];

        Vector3 light_point = uniform_sample_triangle(tri, rand_engine);

        light_prob = 1.0f/(num_lights * tri.area);
        emissive = scene.materials()[scene.triangle_materials()[tri_index]].emissive;
        geo_term = compute_geometric_term_for_light_sample(scene, origin, light_point, tri.normal);

        return light_point;
    }

    else
    {
        size_t sphere_index = scene.emissive_sphere_indices()[light_sample - scene.emissive_tri_indices().size()];
        const Sphere& sphere = scene.spheres()[sphere_index];

        // sample the sphere in the direction to the point
        Vector3 light_point = uniform_sample_sphere_in_direction(sphere, origin - sphere.center, rand_engine);

        Vector3 normal = (light_point - sphere.center).normalized();

        // We sample a hemisphere, so take the surface area/2 for the sampled area
        light_prob = 1.0f/(num_lights * (sphere.surface_area/2.0f));
        emissive = scene.materials()[scene.sphere_materials()[sphere_index]].emissive;
        geo_term = compute_geometric_term_for_light_sample(scene, origin, light_point, normal);

        return light_point;
    }
}