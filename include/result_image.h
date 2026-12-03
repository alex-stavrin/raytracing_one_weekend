#pragma once

#include <string>
#include <fstream>
#include <memory>

#include "math/color.h"

class ResultImage final
{
    public:
        ResultImage(const ResultImage&) = delete;
        ResultImage& operator=(const ResultImage&) = delete;
        static void init(const std::string& result_file_name, int n_width, double n_aspect_ratio);
        static int get_width() {return instance->width;};
        static int get_height() {return instance->height;};
        static double get_aspect_ratio() {return instance->aspect_ratio;};
        static void write_pixel_color(const Color& color);
    private:
        ResultImage(const std::string& result_file_name, int n_width, double n_aspect_ratio);

        static ResultImage& get()
        {
            return *instance;
        }

        static inline std::unique_ptr<ResultImage> instance = nullptr;

        int width;
        int height;
        double aspect_ratio;
        std::ofstream result_image;

};