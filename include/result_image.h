#pragma once

#include <string>
#include <fstream>
#include "math/color.h"

class ResultImage final
{
    public:
        ResultImage(const std::string& result_file_name, int n_width, int n_weight);
        int get_width() const {return width;};
        void write_pixel_color(const Color& color);
    private:
        int width;
        int height;
        std::ofstream result_image;
};