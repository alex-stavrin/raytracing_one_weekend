#pragma once

#include <memory>

#include "math/ray.h"
#include "math/color.h"
#include "math/point3.h"

class Camera
{
    public:
        Camera(const Camera&) = delete;
        Camera& operator=(const Camera&) = delete;

        static void init(double n_viewport_height, double n_focal_lenght, const Point3& n_position);

        static double get_viewport_width() {return instance->viewport_width;};
        static double get_viewport_height() {return instance->viewport_height;};
        static double get_viewport_focal_length() {return instance->focal_length;};
        static Color shoot_rays_to_pixel(int i, int j);
        Color get_ray_color(const Ray& ray);
        static const Point3& get_position() {return instance->position;};
    private:

        Camera(double n_viewport_height, double n_focal_length, const Point3& n_position);

        static inline std::unique_ptr<Camera> instance = nullptr;

        double viewport_width = 0.0;
        double viewport_height = 2.0;
        double focal_length = 1.0;
        Point3 position = Point3(0.0, 0.0, 0.0);
        Vector3 pixel_00_location;
        Vector3 pixel_delta_u;
        Vector3 pixel_delta_v;
        int samples_per_pixel = 10;
};