#include "metal.h"

bool Metal::scatter(const Ray& ray_in, const HitRecord& hit_record, Color& attenuation, Ray& scattered_ray) const
{
    Vector3 reflection_direction = reflect(ray_in.get_direction(), hit_record.normal);
    reflection_direction = unit_vector(reflection_direction) + (fuzz * Vector3::random_unit_vector());
    scattered_ray = Ray(hit_record.point, reflection_direction);
    attenuation = albedo;
    return dot(scattered_ray.get_direction(), hit_record.normal) > 0;
}