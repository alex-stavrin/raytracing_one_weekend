#pragma once

#include <numbers>
#include <random>
#include <thread>
#include <functional>

inline double degrees_to_radians(double degrees)
{
    return degrees * std::numbers::pi / 180.0;
}

inline unsigned int make_thread_seed()
{
    auto random_os_integer = std::random_device{}();
    std::thread::id thread_id = std::this_thread::get_id();
    unsigned hashed_id = std::hash<std::thread::id>{}(thread_id);
    return random_os_integer ^ hashed_id;
}

inline double random_double()
{
    thread_local std::uniform_real_distribution<double> distribution(0.0, 1.0);
    thread_local std::mt19937 generator(make_thread_seed());
    return distribution(generator);
}

inline double random_double(double min, double max)
{
    return min + (max - min) * random_double();
}