#include "result_image.h"

#include <fstream>
#include <iostream>

ResultImage::ResultImage(const std::string& result_file_name, int n_width, int n_height) :
width(n_width), height(n_height)
{
    // open the image we will write to
    result_image = std::ofstream("image.ppm");
    if(!result_image)
    {
        std::cerr << "Failed to open result image.\n"; 
    }

    result_image << "P3\n" << width << " " << height << "\n255\n";
}

void ResultImage::write_pixel_color(const Color& color)
{
    const double int_const = 255.999;
    int int_red = int(int_const * color.x());
    int int_green = int(int_const * color.y());
    int int_blue = int(int_const * color.z());
    
    result_image << int_red << " " << int_green << " " << int_blue << "\n";
}