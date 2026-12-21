#include "lambertian.h"

bool Lambertian::scatter(const Ray& ray_in, const HitRecord& hit_record, Color& attenuation, Ray& scattered_ray) const
{
    Vector3 scatter_direction = hit_record.normal + Vector3::random_unit_vector();
    if (scatter_direction.near_zero()) scatter_direction = hit_record.normal; 
    scattered_ray = Ray(hit_record.point, scatter_direction);
    attenuation = albedo;
    return true;
}