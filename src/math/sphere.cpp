#include "math/sphere.h"
#include <cmath>

Sphere::Sphere(double n_radius, const Vector3& n_center) : radius(n_radius), center(n_center)
{

}

double Sphere::interects_ray(const Ray& ray)
{
    Vector3 oc = center - ray.get_origin();
    double a = dot(ray.get_direction(), ray.get_direction());
    double b = -2.0 * dot(ray.get_direction(), oc);
    double c = dot(oc, oc) - radius * radius;
    double discriminant = b * b - 4 * a * c;
    
    if (discriminant < 0)
    {
        return -1.0;
    }
    else
    {
        return (-b - std::sqrt(discriminant)) / (2.0 * a);
    }
}