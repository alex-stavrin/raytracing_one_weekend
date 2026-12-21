#include "indicators.hpp"
#include "result_image.h"
#include "camera.h"
#include "world.h"
#include "math/sphere.h"
#include "lambertian.h"
#include "metal.h"

#include <algorithm>
#include <atomic>
#include <chrono>
#include <thread>
#include <vector>
#include <iostream>
#include <memory>

int main()
{
    
    const int image_width = 1080;
    const double aspect_ratio = 16.0 / 9.0;
    ResultImage::init("result_image.ppm", image_width, aspect_ratio);
    Camera::init(2.0, 1.0, Point3(0.0, 0.0, 0.0));
    Camera::set_samples_per_pixel(100);
    
    // Setup options for progress bar
    indicators::ProgressBar bar{
        indicators::option::BarWidth{50},
        indicators::option::Start{"["},
        indicators::option::Fill{"="},
        indicators::option::Lead{"}"},
        indicators::option::Remainder{" "},
        indicators::option::End{"]"},
        indicators::option::PostfixText{"Rendering image..."},
        indicators::option::ForegroundColor{indicators::Color::green},
        indicators::option::ShowElapsedTime{true},
        indicators::option::FontStyles{std::vector<indicators::FontStyle>{indicators::FontStyle::bold}}
    };
    indicators::show_console_cursor(false);

    World::init();

    std::shared_ptr<Material> material_ground = std::make_shared<Lambertian>(Color(0.8, 0.8, 0.0));
    std::shared_ptr<Material> material_sphere_center = std::make_shared<Lambertian>(Color(0.1, 0.2, 0.5));
    std::shared_ptr<Material> material_sphere_left = std::make_shared<Metal>(Color(0.8, 0.8, 0.8), 0.3);
    std::shared_ptr<Material> material_sphere_right = std::make_shared<Metal>(Color(0.8, 0.6, 0.2), 1.0);

    std::shared_ptr<Sphere> sphere_ground = std::make_shared<Sphere>(100.0, Point3(0.0, -100.5, -1.0), material_ground);
    std::shared_ptr<Sphere> sphere_center = std::make_shared<Sphere>(0.5, Point3(0.0, 0.0, -1.2), material_sphere_center);
    std::shared_ptr<Sphere> sphere_left = std::make_shared<Sphere>(0.5, Point3(-1.0, 0.0, -1.0), material_sphere_left);
    std::shared_ptr<Sphere> sphere_right = std::make_shared<Sphere>(0.5, Point3(1.0,  0.0, -1.0), material_sphere_right);

    World::add_hittable(sphere_ground);
    World::add_hittable(sphere_center);
    World::add_hittable(sphere_left);
    World::add_hittable(sphere_right);
    
    const int width = ResultImage::get_width();
    const int height = ResultImage::get_height();

    const int tile_size = 32;
    const int total_tiles_x = (width + tile_size - 1) / tile_size;
    const int total_tiles_y = (height + tile_size - 1) / tile_size;
    const int total_tiles = total_tiles_x * total_tiles_y;

    std::atomic<int> next_tile{0};
    std::atomic<int> completed_tiles{0};

    unsigned number_of_threads = std::thread::hardware_concurrency();
    std::cout << "Using " << number_of_threads << " threads." << std::endl;

    std::vector<std::thread> workers;
    workers.reserve(number_of_threads);

    for(unsigned thread_index = 0; thread_index < number_of_threads; thread_index++)
    {
        workers.emplace_back([&]()
        {
            while (true)
            {
                int tile_index = next_tile.fetch_add(1, std::memory_order_relaxed);
                if (tile_index >= total_tiles) break;

                int tile_x = tile_index % total_tiles_x;
                int tile_y = tile_index / total_tiles_x;

                int x_start = tile_x * tile_size;
                int y_start = tile_y * tile_size;
                int x_end = std::min(x_start + tile_size, width);
                int y_end = std::min(y_start + tile_size, height);

                for (int j = y_start; j < y_end; j++)
                {
                    for(int i = x_start; i < x_end; i++)
                    {
                        Color ray_result_color = Camera::shoot_rays_to_pixel(i, j);
                        ResultImage::write_pixel_color(i, j, ray_result_color);
                    }
                }

                completed_tiles.fetch_add(1, std::memory_order_relaxed);
            }
        });
    }

    while (true)
    {
        int done_tiles = completed_tiles.load(std::memory_order_relaxed);
        bar.set_progress((static_cast<double>(done_tiles) / total_tiles) * 100.0f);
        if (done_tiles >= total_tiles) break;
        std::this_thread::sleep_for(std::chrono::milliseconds(50));
    }

    for(auto& worker : workers)
    {
        worker.join();
    }

    ResultImage::save();
    indicators::show_console_cursor(true);
    return 0;
}