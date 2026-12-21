#pragma once

#include "math/point3.h"
#include "math/ray.h"
#include "hittable.h"
#include "material.h"

#include <memory>

class Sphere : public Hittable
{
    public:
        Sphere(double n_radius, const Vector3& n_center, std::shared_ptr<Material> n_material);
        bool hit(const Ray& ray, const Interval& interval, HitRecord& hit_record) const override;

    private:
        double radius;
        Point3 center;
        std::shared_ptr<Material> material;
};