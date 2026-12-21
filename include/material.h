#pragma once

#include "math/color.h"
#include "math/ray.h"

class HitRecord;

class Material
{
    public:
        virtual ~Material() = default;      
        virtual bool scatter(const Ray& ray_in, const HitRecord& hit_record, Color& attenuation, Ray& scattered_ray) const = 0;
};