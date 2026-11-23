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

    BVHNode(const Triangle& tri, uint32_t index):
        type_(BVHNodeType::TriangleLeaf),
        node_{.triangle_leaf = TriangleLeaf{index, tri}},
        aabb_(compute_aabb())
    {}

    BVHNode(const Sphere& sphere, uint32_t index):
        type_(BVHNodeType::SphereLeaf),
        node_{.sphere_leaf = SphereLeaf{index, sphere}},
        aabb_(compute_aabb())
    {}

    BVHNode(const AABBCluster& aabbs, BVHNode* const (&children)[8]):
        type_(BVHNodeType::Internal),
        node_{.internal_node = InternalNode{aabbs, {}}},
        aabb_(compute_aabb())
    {
        for(size_t i = 0; i < 8; i++)
        {
            node_.internal_node.sub_bvhs[i] = children[i];
        }
    }

private:
    struct InternalNode
    {
        // axis aligned bounding boxes - one for each contained BVH
        AABBCluster aabbs;
        BVHNode* sub_bvhs[8];
    };

    struct TriangleLeaf
    {
        // index of contained triangle in the scene
        size_t tri_index;
        Triangle triangle;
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
    // TODO: standard heap-based tree structure for now - probably change this
    BVHNode* root_;
};