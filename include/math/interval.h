#pragma once

#include <limits>

class Interval
{
    public:
        double min;
        double max;

        Interval() : min(+std::numeric_limits<double>::infinity()), max(-std::numeric_limits<double>::infinity()) {}
        Interval(double n_min, double n_max) : min(n_min), max(n_max) {};

        double size() const {return max - min; };
        bool contains(double x) const {return x >= min && x <= max;};
        bool surrounds(double x) const {return x > min && x < max;};

        double clamp(double x) const
        {
            if (x < min) return min;
            if (x > max) return max;
            return x;
        }
        
        static const Interval empty, universe;
};

inline const Interval Interval::empty = Interval();
inline const Interval Interval::universe = Interval(-std::numeric_limits<double>::infinity(),
    std::numeric_limits<double>::infinity());