#include "metal.h"

bool Metal::scatter(const Ray& ray_in, const HitRecord& hit_record, Color& attenuation, Ray& scattered_ray) const
{
    Vector3 reflection_direction = reflect(ray_in.get_direction(), hit_record.normal);
    scattered_ray = Ray(hit_record.point, reflection_direction);
    attenuation = albedo;
    return true;
}