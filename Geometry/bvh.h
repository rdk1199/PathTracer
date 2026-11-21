#pragma once

#include <cstdint>

#include "aabb.h"
#include "triangle.h"

#include "ray.h"

struct HitRecord
{
    bool hit;
    float t;
    Vector3 point;
    Vector3 normal;
};

struct BVHNode
{
    friend class BVH;
public:
    enum class BVHNodeType {Internal, Leaf};

    static HitRecord ray_intersects_bvh_node(const Ray& ray, const BVHNode& node);

private:
    struct InternalNode
    {
        // axis aligned bounding boxes - one for each contained BVH
        AABBCluster aabbs;
        BVHNode* sub_bvhs[8];
    };

    struct Leaf
    {
        // index of contained triangle in the scene
        uint32_t tri_index;
        Triangle triangle;
    };

    BVHNodeType type_;
    union {
        InternalNode internal_node;
        Leaf leaf;
    } node_;
};

class BVH
{
public:
    inline static HitRecord ray_intersects_bvh(const Ray& ray, const BVH& bvh)
    {
        return BVHNode::ray_intersects_bvh_node(ray, bvh.root_);
    }
private:
    BVHNode root_;
};