#include "math/sphere.h"
#include <cmath>

Sphere::Sphere(double n_radius, const Vector3& n_center) : radius(n_radius), center(n_center)
{

}

bool Sphere::hit(const Ray& ray, double t_min, double t_max, HitRecord& hit_record) const
{
    Vector3 oc = center - ray.get_origin();
    double a = ray.get_direction().length_squared();
    double h = dot(ray.get_direction(), oc);
    double c = oc.length_squared() - radius * radius;
    
    double discriminant = h*h - a*c;
    if (discriminant < 0) return false;

    double discriminant_square = std::sqrt(discriminant);
    
    double root = (h - discriminant_square) / a;
    if (root <= t_min || root >= t_max)
    {
        root = (h + discriminant_square) / a;
        if(root <= t_min || root >= t_max)
        {
            return false;
        }
    }

    hit_record.t = root;
    hit_record.point = ray.at(hit_record.t);
    Vector3 outward_normal = (hit_record.point - center) / radius;
    hit_record.set_face_normal(ray, outward_normal);

    return true;

}