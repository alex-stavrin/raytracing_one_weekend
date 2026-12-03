#pragma once

#include "math/vector3.h"
#include "math/ray.h"

class Sphere
{
    public:
        Sphere(double n_radius, const Vector3& n_center);
        double interects_ray(const Ray& ray);
    private:
        double radius;
        Vector3 center;
};