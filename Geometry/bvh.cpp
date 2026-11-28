#include "bvh.h"

#include <bitset>
#include <cassert>
#include <iostream>
#include <limits>

#include "aabb.h"
#include "intersection.h"
#include "vector3.h"

AABB BVHNode::compute_aabb()
{
    switch(type_)
    {
    case BVHNodeType::Internal:
    {
        const AABBCluster& aabbs = node_.internal_node.aabbs;
        const size_t& num_aabbs = node_.internal_node.num_aabbs;

        // assume at least one valid AABB
        Vector3 start_min = {aabbs.mins_x[0], aabbs.mins_y[0], aabbs.mins_z[0]};
        Vector3 start_max = {aabbs.maxs_x[0], aabbs.maxs_y[0], aabbs.maxs_z[0]};
        AABB out_aabb{start_min, start_max};  

        for(size_t i = 1; i < num_aabbs; i++)
        {
            Vector3 min = {aabbs.mins_x[i], aabbs.mins_y[i], aabbs.mins_z[i]};
            Vector3 max = {aabbs.maxs_x[i], aabbs.maxs_y[i], aabbs.maxs_z[i]};
            out_aabb = AABB::combine(out_aabb, AABB{min, max});
        }

        return out_aabb;
    }
    case BVHNodeType::TriangleLeaf:
    {
        const TriangleLeaf& tri_leaf = node_.triangle_leaf;

        // assume at least 1 valid tri
        AABB aabb = AABB::aabb_of_triangle(tri_leaf.tris[0]);

        for(size_t i = 0; i < tri_leaf.num_tris; i++)
        {
            aabb = AABB::combine(aabb, AABB::aabb_of_triangle(tri_leaf.tris[i]));
        }
        return aabb;
    }
    case BVHNodeType::SphereLeaf:
    {
        const Sphere& sphere = node_.sphere_leaf.sphere;
        return AABB::aabb_of_sphere(sphere);
    }
    default:
        abort();
    }
}

HitRecord BVHNode::ray_intersects_bvh_node(const Ray& ray, const BVHNode& node)
{
    // TODO: Make this less gross
    HitRecord record;
    record.hit = false;

    switch(node.type_)
    {
        case BVHNodeType::Internal:
        {
            const AABBCluster& aabbs = node.node_.internal_node.aabbs;
            uint8_t hits = ray_intersects_aabbs((float*)&ray, (float*)&aabbs, (float*)(&aabbs.maxs_x));

            if(!hits)
            {
                record.hit = false;
                return record;
            }

            record.t = std::numeric_limits<float>::max();
            BVHNode* const* sub_nodes = node.node_.internal_node.sub_bvhs;
            for(int i = 0; i < 8; i++)
            {
                if(1 & hits >> i)
                {
                    HitRecord sub_hit_record = ray_intersects_bvh_node(ray, *sub_nodes[i]);
                    if(sub_hit_record.hit && sub_hit_record.t <= record.t)
                    { 
                        record = sub_hit_record;
                    }
                }
            }
            return record;
        }
        case BVHNodeType::TriangleLeaf:
        {
            const TriangleCluster& tri_cluster = node.node_.triangle_leaf.tri_cluster;
            float t[8];

            uint8_t hits = ray_intersects_triangles((float*)&ray, (float*)&tri_cluster, kEpsilon, t);

            if(!hits)
            {
                record.hit = false;
                return record;
            }

            // Could be multiple hits, so find the closest
            float best_t = std::numeric_limits<float>::max();
            size_t best_i = ~0ULL;

            for(int i = 0; i < 8; i++)
            {
                if(1 & hits >> i)
                {
                    if(t[i] < best_t)
                    {
                        best_t = t[i];
                        best_i = i;
                    }
                }
            }

            assert(best_i < node.node_.triangle_leaf.num_tris);

            const Triangle& tri = node.node_.triangle_leaf.tris[best_i];

            record.hit = true;
            record.t = best_t;
            record.point = ray.origin + best_t * ray.dir;
            record.normal = Vector3::dot(ray.dir, tri.normal) > 0 ? -tri.normal : tri.normal;
            record.primitive = Primitive::Triangle;
            record.index = node.node_.triangle_leaf.tri_indices[best_i];
            return record;
        }
        case BVHNodeType::SphereLeaf:
        {
            float t;
            const Sphere& sphere = node.node_.sphere_leaf.sphere;
            if(ray_intersects_sphere(ray, sphere, t))
            {
                record.hit = true;
                record.t = t;
                record.point = ray.origin + t * ray.dir;
                Vector3 normal = (record.point - sphere.center).normalized();
                record.normal = Vector3::dot(ray.dir, normal) > 0 ? -normal : normal;
                record.primitive = Primitive::Sphere;
                record.index = node.node_.sphere_leaf.sphere_index;
                return record;
            }
            else
            {
                record.hit = false;
                return record;
            }
        }
    }

    // Should not end up here
    abort();
    return record;
}

std::vector<BVHNode*> BVH::construct_triangle_leaves(const std::vector<Triangle>& triangles) const
{
    // ugh
    struct IndexedTriangle
    {
        Triangle tri;
        size_t index;
        AABB aabb;
    };

    std::vector<IndexedTriangle> work_list;

    // return vector
    std::vector<BVHNode*> nodes;

    for(size_t i = 0; i < triangles.size(); i++)
    {
        work_list.push_back(IndexedTriangle{triangles[i], i, AABB::aabb_of_triangle(triangles[i])});
    }

    Triangle tris[8];
    size_t tri_indices[8];

    while(work_list.size() > 8)
    {
        //find the "smallest" triangle in terms of AABB surface area;
        float best_sa = std::numeric_limits<float>::max();
        size_t best_i = ~0ULL;

        for(size_t i = 0; i < work_list.size(); i++)
        {
            float sa = work_list[i].aabb.surface_area();
            if(sa < best_sa)
            {
                best_i = i;
                best_sa = sa;
            }
        }

        tris[0] = work_list[best_i].tri;
        tri_indices[0] = work_list[best_i].index;

        AABB current_aabb = work_list[best_i].aabb;

        // remove best entry
        work_list[best_i] = work_list.back();
        work_list.pop_back();

        // add remaining items
        for(size_t i = 1; i < 8; i++)
        {
            float best_sa = std::numeric_limits<float>::max();
            size_t best_j = ~0ULL;

            for(size_t j = 0; j < work_list.size(); j++)
            {
                AABB new_aabb =  AABB::combine(current_aabb, work_list[j].aabb);
                float sa = new_aabb.surface_area();
                if(sa < best_sa)
                {
                    best_sa = sa;
                    best_j = j;
                }
            }

            // found the best one
            tris[i] = work_list[best_j].tri;
            tri_indices[i] = work_list[best_j].index;

            current_aabb = AABB::combine(current_aabb, work_list[best_j].aabb);

            // remove the chosen tri
            work_list[best_j] = work_list.back();
            work_list.pop_back();
        }

        nodes.push_back(new BVHNode(tris, tri_indices, 8));
    }

    // Finish with remaining items
    if(work_list.empty())
    {
        return nodes;
    }

    for(size_t i = 0; i < work_list.size(); i++)
    {
        tris[i] = work_list[i].tri;
        tri_indices[i] = work_list[i].index;
    }

    nodes.push_back(new BVHNode(tris, tri_indices, work_list.size()));

    return nodes;
}

BVH::BVH(const std::vector<Triangle>& tris, const std::vector<Sphere>& spheres)
{
    // Don't allow empty scenes
    // TODO: keep this? why not?
    assert(tris.size() + spheres.size() > 0);

    std::vector<BVHNode*> work_list = construct_triangle_leaves(tris);

    for(size_t i = 0; i < spheres.size(); i++)
    {
        work_list.push_back(new BVHNode(spheres[i], i));
    }

    // Greedy construction - keep going until there's < 8 elements
    while(work_list.size() > 8)
    {
        // heuristic is to always choose the start with the smallest AABB
        BVHNode* start{};
        size_t best_start_index = ~0ULL;
        float best_aabb_size = std::numeric_limits<float>::max();

        for(size_t i = 0; i < work_list.size(); i++)
        {
            float sa = work_list[i]->aabb().surface_area();
            if (sa < best_aabb_size)
            {
                best_aabb_size = sa;
                start = work_list[i];
                best_start_index = i;
            }
        }


        // construct an internal node with 8 children - first child is the start of the work list
        BVHNode* siblings[8] = {};
        siblings[0] = start;
        AABB current_aabb = start->aabb();
        AABBCluster aabb_cluster;

        aabb_cluster.set_ith_aabb(0, start->aabb());

        // remove the start entry from the work_list
        work_list[best_start_index] = work_list.back();
        work_list.pop_back();

        // gather 7 more children using surface area heuristic
        for(int i = 1; i < 8; i++)
        {
            // find the sibling with lowest surface area total aabb
            float best_sa = std::numeric_limits<float>::max();
            size_t best_sibling_index = ~0ULL;

            for(size_t j = 0; j < work_list.size(); j++)
            {
                AABB aabb = work_list[j]->aabb();
                AABB combined_aabb = AABB::combine(current_aabb, aabb);

                float combined_sa = combined_aabb.surface_area();

                if(combined_sa < best_sa)
                {
                    best_sa = combined_sa;
                    best_sibling_index = j;
                }
            }

            assert(best_sibling_index < work_list.size());

            BVHNode* sibling = work_list[best_sibling_index];
            siblings[i] = sibling;
            current_aabb = AABB::combine(current_aabb, sibling->aabb());

            // remove the new sibling
            work_list[best_sibling_index] = work_list.back();
            work_list.pop_back();

            // put the AABB in the cluster
            aabb_cluster.set_ith_aabb(i, sibling->aabb());
        }
        work_list.push_back(new BVHNode(aabb_cluster, siblings, 8));
    }

    // Put the final remaining items under one root node
    AABBCluster aabb_cluster;
    BVHNode* siblings[8];

    for(size_t i = 0; i < work_list.size(); i++)
    {
        aabb_cluster.set_ith_aabb(i, work_list[i]->aabb());
        siblings[i] = work_list[i];
    }

    for(size_t i = work_list.size(); i < 8; i++)
    {
        aabb_cluster.set_ith_aabb(i, AABB::void_aabb());
        siblings[i] = nullptr;
    }

    root_ = new BVHNode(aabb_cluster, siblings, work_list.size());
}