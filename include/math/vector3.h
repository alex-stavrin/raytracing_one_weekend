#pragma once

#include <iostream>

class Vector3
{
    public:
        double e[3];

        Vector3();
        Vector3(double e0, double e1, double e2);

        double x() const;
        double y() const;
        double z() const;

        Vector3 operator-() const;
        double operator[](int i) const;
        double& operator[](int i);

        Vector3& operator+=(const Vector3& v);
        Vector3& operator*=(double t);
        Vector3& operator/=(double t);

        double length() const;
        double length_squared() const;

        bool near_zero() const;

        static Vector3 random();
        static Vector3 random(double min, double max);
        static Vector3 random_unit_vector();
        static Vector3 random_on_hemisphere(const Vector3& hemisphere_normal);
};

std::ostream& operator<<(std::ostream& out, const Vector3& v);
Vector3 operator+(const Vector3& u, const Vector3& v);
Vector3 operator-(const Vector3& u, const Vector3& v);
Vector3 operator*(const Vector3& u, const Vector3& v);
Vector3 operator*(double t, const Vector3& v);
Vector3 operator*(const Vector3& v, double t);
Vector3 operator/(const Vector3& v, double t);
double dot(const Vector3& u, const Vector3& v);
Vector3 cross(const Vector3& u, const Vector3& v);
Vector3 unit_vector(const Vector3& v);
Vector3 reflect(const Vector3& incoming_vector, const Vector3& normal);