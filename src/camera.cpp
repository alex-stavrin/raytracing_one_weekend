#include "camera.h"
#include "math/ray.h"
#include "result_image.h"
#include "math/sphere.h"
#include "world.h"
#include "utilities.h"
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

Vector3 sample_square()
{
    return Vector3(random_double() - 0.5, random_double() - 0.5, 0);
}

Color Camera::get_ray_color(const Ray& ray, int current_ray_depth)
{
    if (current_ray_depth <= 0) return Color(0.0, 0.0, 0.0);

    HitRecord hit_record;
    if(World::get_hittable_list().hit(ray, Interval(0.001, std::numeric_limits<double>::infinity()), hit_record))
    {
        Ray scattered_ray;
        Color attenuation;
        if(hit_record.material->scatter(ray, hit_record, attenuation, scattered_ray))
        {
            return attenuation * get_ray_color(scattered_ray, current_ray_depth - 1);
        }
        else // this should never happen right now?
        {
            return Color(0,0,0);
        }
    }
    else // hit sky
    {
        Vector3 unit_direction = unit_vector(ray.get_direction());
        auto a = 0.5*(unit_direction.y() + 1.0);
        return (1.0-a)*Color(1.0, 1.0, 1.0) + a*Color(0.5, 0.7, 1.0);
    }
}

Color Camera::shoot_rays_to_pixel(int i, int j)
{
    Color final_color(0.0, 0.0, 0.0);
    for(int sample_index = 0; sample_index < instance->samples_per_pixel; sample_index++)
    {
        Vector3 ray_offset = sample_square();
        Vector3 pixel_sample = instance->pixel_00_location + ((i + ray_offset.x()) * instance->pixel_delta_u) 
        + ((j + ray_offset.y()) * instance->pixel_delta_v);
        Vector3 ray_origin = instance->position;
        Vector3 ray_direction = pixel_sample - ray_origin;

        Ray ray(ray_origin, ray_direction);
        final_color += instance->get_ray_color(ray, instance->max_ray_recursion_depth);
    }

    double pixel_samples_scale = 1.0 / instance->samples_per_pixel;
    return final_color * pixel_samples_scale; 
}