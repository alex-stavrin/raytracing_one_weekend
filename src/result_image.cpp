#include "result_image.h"
#include "math/interval.h"

#include <fstream>
#include <iostream>

void ResultImage::init(const std::string& result_file_name, int n_width, double n_aspect_ratio)
{
    instance.reset(new ResultImage(result_file_name, n_width, n_aspect_ratio));
}

ResultImage::ResultImage(const std::string& result_file_name, int n_width, double n_aspect_ratio) :
width(n_width), aspect_ratio(n_aspect_ratio)
{
    height = (width / aspect_ratio);

    // open the image we will write to
    result_image = std::ofstream(result_file_name);
    if(!result_image)
    {
        std::cerr << "Failed to open result image.\n"; 
    }

    result_image << "P3\n" << width << " " << height << "\n255\n";
}

void ResultImage::write_pixel_color(const Color& color)
{
    double red = color.x();
    double green = color.y();
    double blue = color.z();

    const double int_const = 255.999;

    static const Interval intensity(0.000, 0.999);
    int int_red = int(int_const * intensity.clamp(red));
    int int_green = int(int_const * intensity.clamp(green));
    int int_blue = int(int_const * intensity.clamp(blue));
    
    instance->result_image << int_red << " " << int_green << " " << int_blue << "\n";
}