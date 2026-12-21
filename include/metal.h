#pragma once

#include "material.h"
#include "math/color.h"
#include "math/ray.h"
#include "hittable.h"

class Metal : public Material
{
    public:
        Metal(const Color& n_albedo, double n_fuzz) : albedo(n_albedo), fuzz(n_fuzz < 1 ? n_fuzz : 1) {};

        bool scatter(const Ray& ray_in, const HitRecord& hit_record, Color& attenuation, Ray& scattered_ray) const override;

    private:
        Color albedo;
        double fuzz;
};