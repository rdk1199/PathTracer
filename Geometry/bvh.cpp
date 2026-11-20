#include "bvh.h"

#include <limits>

#include "intersection.h"
#include "vector3.h"

HitRecord BVHNode::ray_intersects_bvh_node(const Ray& ray, const BVHNode& node)
{
    // TODO: Make this less gross
    HitRecord record;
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
        case BVHNodeType::Leaf:
        {
            float t;
            const Triangle& tri = node.node_.leaf.triangle;
            if(ray_intersects_triangle(ray, node.node_.leaf.triangle, t))
            {
                record.hit = true;
                record.t = t;
                record.point = ray.origin + t * ray.dir;
                record.normal = Vector3::dot(ray.dir, tri.normal) > 0 ? -tri.normal : tri.normal;
            }
            else
            {
                record.hit = false;
                return record;
            }
        }
    }

    // Should never be hit
    return HitRecord();
}