#pragma once

#include "math/point3.h"
#include "math/ray.h"
#include "hittable.h"

class Sphere : public Hittable
{
    public:
        Sphere(double n_radius, const Vector3& n_center);
        bool hit(const Ray& ray, double t_min, double t_max, HitRecord& hit_record) const override;

    private:
        double radius;
        Point3 center;
};