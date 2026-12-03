#pragma once

#include "math/point3.h"
#include "math/vector3.h"

class Ray
{
    public:
        Ray(const Point3& origin, const Vector3& direction) : origin(origin), direction(direction) {}

        const Point3& get_origin() const {return origin;};
        const Vector3& get_direction() const {return direction;};

        Point3 at(double t) const {return origin + t * direction;};

    private:
        Point3 origin;
        Vector3 direction;
};