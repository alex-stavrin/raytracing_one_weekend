#pragma once

#include "material.h"
#include "math/color.h"
#include "math/ray.h"
#include "hittable.h"

class Lambertian : public Material
{
    public:
        Lambertian(const Color& n_albedo) : albedo(n_albedo) {};

        bool scatter(const Ray& ray_in, const HitRecord& hit_record, Color& attenuation, Ray& scattered_ray) const override;

    private:
        Color albedo;
};