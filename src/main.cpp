#include <indicators.hpp>
#include <result_image.h>

int main()
{
    
    const int image_width = 256;
    const int image_height = 256;
    ResultImage result_image("image.ppm", image_width, image_height);
    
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
    
    const int total_pixels = image_height * image_width;
    int written_pixels = 0;
    // write row by row
    for(int j = 0; j < image_height; j++)
    {
        for(int i = 0; i < image_width; i++)
        {
            // range [0,1]
            auto red = double(i) / (image_width - 1);
            auto green = double(j) / (image_height - 1);
            auto blue = 0.0;
            
            written_pixels++;
            result_image.write_pixel_color(Color(red, green, blue));
        }

        float percent = ((double)written_pixels / total_pixels) * 100.0f;
        bar.set_progress(percent); 
    }
    indicators::show_console_cursor(true);
    return 0;
}