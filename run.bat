@echo off
cmake -S . -B build/release -G Ninja -DCMAKE_BUILD_TYPE=Release || exit /b %errorlevel%
cmake --build build/release || exit /b %errorlevel%
.\build\release\raytracer.exe
magick result_image.ppm result_image.png || exit /b %errorlevel%