#include "indicators.hpp"
#include "result_image.h"
#include "camera.h"
#include "world.h"
#include "math/sphere.h"

int main()
{
    
    const int image_width = 1920;
    const double aspect_ratio = 16.0 / 9.0;
    ResultImage::init("result_image.ppm", image_width, aspect_ratio);
    Camera::init(2.0, 1.0, Point3(0.0, 0.0, 0.0));
    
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

    World::add_hittable(std::make_shared<Sphere>( 0.5, Point3(0,0,-1)));
    World::add_hittable(std::make_shared<Sphere>(100, Point3(0,-100.5,-1)));
    
    const int total_pixels = ResultImage::get_height() * ResultImage::get_width();
    int written_pixels = 0;
    // write row by row
    for(int j = 0; j < ResultImage::get_height(); j++)
    {
        for(int i = 0; i < ResultImage::get_width(); i++)
        {
            // range [0,1]
            auto red = double(i) / (ResultImage::get_width() - 1);
            auto green = double(j) / (ResultImage::get_height() - 1);
            auto blue = 0.0;
            
            written_pixels++;
            Color ray_result_color = Camera::shoot_rays_to_pixel(i, j);
            ResultImage::write_pixel_color(ray_result_color);
        }

        float percent = ((double)written_pixels / total_pixels) * 100.0f;
        bar.set_progress(percent); 
    }
    indicators::show_console_cursor(true);
    return 0;
}