#include "camera.h"
#include "math/ray.h"
#include "result_image.h"
#include "math/sphere.h"
#include "world.h"
#include <limits>

void Camera::init(double n_viewport_height, double n_focal_length, const Point3& n_position)
{
    instance.reset(new Camera(n_viewport_height, n_focal_length, n_position));
}

Camera::Camera(double n_viewport_height, double n_focal_length, const Point3& n_position)
    : viewport_height(n_viewport_height), focal_length(n_focal_length), position(n_position)
{
    viewport_width = viewport_height * (double(ResultImage::get_width()) / ResultImage::get_height()); 

    Vector3 viewport_u = Vector3(viewport_width, 0, 0);
    Vector3 viewport_v = Vector3(0, -viewport_height, 0);

    pixel_delta_u = viewport_u / ResultImage::get_width();
    pixel_delta_v = viewport_v / ResultImage::get_height();

    Vector3 viewport_upper_left = position - Vector3(0, 0, focal_length) - viewport_u / 2 - viewport_v / 2;
    pixel_00_location = viewport_upper_left + 0.5 * (pixel_delta_u + pixel_delta_v);
}

Color Camera::shoot_ray_to_pixel(int i, int j)
{
    Vector3 pixel_center = instance->pixel_00_location + (i * instance->pixel_delta_u) + (j * instance->pixel_delta_v);
    Vector3 ray_direction = pixel_center - instance->position;
    Ray ray(instance->position, ray_direction);

    HitRecord hit_record;
    if (World::get_hittable_list().hit(ray,  Interval(0, std::numeric_limits<double>::infinity()),hit_record))
    {
        return 0.5 * (hit_record.normal + Color(1,1,1));
    }
    else
    {
        Vector3 unit_direction = unit_vector(ray.get_direction());
        auto a = 0.5*(unit_direction.y() + 1.0);
        return (1.0-a)*Color(1.0, 1.0, 1.0) + a*Color(0.5, 0.7, 1.0);
    }
}