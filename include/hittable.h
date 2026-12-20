#pragma once

#include "math/ray.h"
#include "math/point3.h"
#include "math/vector3.h"
#include "math/interval.h"

#include <memory>

class Material;

class HitRecord
{
    public:
        Point3 point;
        Vector3 normal;
        double t;
        bool is_front_face;
        std::shared_ptr<Material> material;

        void set_face_normal(const Ray& ray, const Vector3& outward_normal)
        {
            is_front_face = dot(ray.get_direction(), outward_normal) < 0;
            normal = is_front_face ? outward_normal : -outward_normal;
        }
};

class Hittable
{
    public:;

        virtual ~Hittable() = default;
        virtual bool hit(const Ray& ray, const Interval& interval, HitRecord& hit_record) const = 0;
};