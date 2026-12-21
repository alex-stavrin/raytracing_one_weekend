#include "math/vector3.h"
#include "utilities.h"

#include <cmath>

Vector3::Vector3() : e{0, 0, 0}
{
}

Vector3::Vector3(double e0, double e1, double e2) : e{e0, e1, e2}
{
}

double Vector3::x() const
{
    return e[0];
}

double Vector3::y() const
{
    return e[1];
}

double Vector3::z() const
{
    return e[2];
}

Vector3 Vector3::operator-() const
{
    return Vector3(-e[0], -e[1], -e[2]);
}

double Vector3::operator[](int i) const
{
    return e[i];
}

double& Vector3::operator[](int i)
{
    return e[i];
}

Vector3& Vector3::operator+=(const Vector3& v)
{
    e[0] += v.e[0];
    e[1] += v.e[1];
    e[2] += v.e[2];
    return *this;
}

Vector3& Vector3::operator*=(double t)
{
    e[0] *= t;
    e[1] *= t;
    e[2] *= t;
    return *this;
}

Vector3& Vector3::operator/=(double t)
{
    return *this *= 1 / t;
}

double Vector3::length() const
{
    return std::sqrt(length_squared());
}

double Vector3::length_squared() const
{
    return e[0] * e[0] + e[1] * e[1] + e[2] * e[2];
}

Vector3 Vector3::random()
{
    return Vector3(random_double(), random_double(), random_double());
}

Vector3 Vector3::random(double min, double max)
{
    return Vector3(random_double(min, max), random_double(min, max), random_double(min, max));
}

Vector3 Vector3::random_unit_vector()
{
    while (true)
    {
        Vector3 random_vector = Vector3::random(-1.0, 1.0);
        double squared_length_of_random_vector = random_vector.length_squared();
        if (1e-160 < squared_length_of_random_vector && squared_length_of_random_vector <= 1)
        {
            return random_vector / std::sqrt(squared_length_of_random_vector);
        }
    }
}

Vector3 Vector3::random_on_hemisphere(const Vector3& hemisphere_normal)
{
    Vector3 unit_vector = random_unit_vector();
    if(dot(unit_vector, hemisphere_normal) > 0.0)
    {
        return unit_vector;
    }
    else
    {
        return -unit_vector;
    }
}

bool Vector3::near_zero() const
{
    auto limit = 1e-8;

    double x_abs = std::fabs(e[0]);
    double y_abs = std::fabs(e[1]);
    double z_abs = std::fabs(e[2]);

    return (x_abs < limit && y_abs < limit && z_abs < limit);
}

std::ostream& operator<<(std::ostream& out, const Vector3& v)
{
    return out << v.e[0] << ' ' << v.e[1] << ' ' << v.e[2];
}

Vector3 operator+(const Vector3& u, const Vector3& v)
{
    return Vector3(u.e[0] + v.e[0], u.e[1] + v.e[1], u.e[2] + v.e[2]);
}

Vector3 operator-(const Vector3& u, const Vector3& v)
{
    return Vector3(u.e[0] - v.e[0], u.e[1] - v.e[1], u.e[2] - v.e[2]);
}

Vector3 operator*(const Vector3& u, const Vector3& v)
{
    return Vector3(u.e[0] * v.e[0], u.e[1] * v.e[1], u.e[2] * v.e[2]);
}

Vector3 operator*(double t, const Vector3& v)
{
    return Vector3(t * v.e[0], t * v.e[1], t * v.e[2]);
}

Vector3 operator*(const Vector3& v, double t)
{
    return t * v;
}

Vector3 operator/(const Vector3& v, double t)
{
    return (1 / t) * v;
}

double dot(const Vector3& u, const Vector3& v)
{
    return u.e[0] * v.e[0] + u.e[1] * v.e[1] + u.e[2] * v.e[2];
}

Vector3 cross(const Vector3& u, const Vector3& v)
{
    return Vector3(
        u.e[1] * v.e[2] - u.e[2] * v.e[1],
        u.e[2] * v.e[0] - u.e[0] * v.e[2],
        u.e[0] * v.e[1] - u.e[1] * v.e[0]
    );
}

Vector3 unit_vector(const Vector3& v)
{
    return v / v.length();
}

Vector3 reflect(const Vector3& incoming_vector, const Vector3& normal)
{
    return incoming_vector - 2 * dot(incoming_vector, normal) * normal;
}