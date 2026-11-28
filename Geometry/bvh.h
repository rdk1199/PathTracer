#pragma once

#include <cstdint>
#include <vector>

#include "aabb.h"
#include "triangle.h"
#include "sphere.h"

#include "ray.h"

enum class Primitive {Triangle, Sphere};

struct HitRecord
{
    bool hit = false;
    float t;
    Vector3 point;
    Vector3 normal;
    Primitive primitive;
    size_t index;
};

struct BVHNode
{
    friend class BVH;
public:
    enum class BVHNodeType {Internal, TriangleLeaf, SphereLeaf};

    static HitRecord ray_intersects_bvh_node(const Ray& ray, const BVHNode& node);

    // get minimal AABB for this node
    AABB aabb() {return aabb_;}

    BVHNode(const Triangle (&tris)[8], const size_t (&indices) [8], size_t num_tris):
        type_(BVHNodeType::TriangleLeaf),
        node_{.triangle_leaf = TriangleLeaf(tris, indices, num_tris)},
        aabb_(compute_aabb())
    {}

    BVHNode(const Sphere& sphere, uint32_t index):
        type_(BVHNodeType::SphereLeaf),
        node_{.sphere_leaf = SphereLeaf{index, sphere}},
        aabb_(compute_aabb())
    {}

    BVHNode(const AABBCluster& aabbs, BVHNode* const (&children)[8], size_t num_aabbs):
        type_(BVHNodeType::Internal),
        node_{.internal_node = InternalNode{aabbs, {}, num_aabbs}},
        aabb_(compute_aabb())
    {
        for(size_t i = 0; i < 8; i++)
        {
            // invalid children will be null
            node_.internal_node.sub_bvhs[i] = children[i];
        }
    }

private:
    struct InternalNode
    {
        // axis aligned bounding boxes - one for each contained BVH
        AABBCluster aabbs;
        BVHNode* sub_bvhs[8];
        size_t num_aabbs;
    };

    struct TriangleLeaf
    {
        TriangleCluster tri_cluster;
        // indices of contained triangles in the scene
        size_t tri_indices[8];
        Triangle tris[8];

        //number of valid triangles in this leaf
        size_t num_tris; 

        TriangleLeaf(const Triangle (&tris_)[8], const size_t (&tri_indices_) [8], size_t num_tris_):
            tri_cluster{},
            tri_indices{},
            tris{},
            num_tris(num_tris_)
        {
            for(size_t i = 0; i < num_tris; i++)
            {
                tris[i] = tris_[i];
                tri_indices[i] = tri_indices_[i];
                tri_cluster.set_ith_triangle(i, tris_[i]);
            }

            for(size_t i = num_tris; i < 8; i++)
            {
                tris[i] = Triangle::void_triangle();
                tri_indices[i] = ~0ULL;
                tri_cluster.set_ith_triangle(i, Triangle::void_triangle());
            }
        }
    };

    struct SphereLeaf
    {
        // index of sphere contained in the scene
        size_t sphere_index;
        Sphere sphere;
    };

    AABB compute_aabb();

    BVHNodeType type_;
    union {
        InternalNode internal_node;
        TriangleLeaf triangle_leaf;
        SphereLeaf sphere_leaf;
    } node_;

    // AABB for this whole node
    AABB aabb_;
};

// NOTE : This object controls heap memory which is not properly cleaned up - I do not care
class BVH
{
public:
    // build BVH around triangles and spheres
    BVH(const std::vector<Triangle>& tris, const std::vector<Sphere>& spheres);

    inline static HitRecord ray_intersects_bvh(const Ray& ray, const BVH& bvh)
    {
        return BVHNode::ray_intersects_bvh_node(ray, *bvh.root_);
    }
private:

    // construct the triangle leaf nodes for BVH construction
    std::vector<BVHNode*> construct_triangle_leaves(const std::vector<Triangle>& tris) const;

    // TODO: standard heap-based tree structure for now - probably change this
    BVHNode* root_;
};