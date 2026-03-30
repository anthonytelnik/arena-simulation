/**
 * @file Vector3.cpp
 *
 * @copyright 2026 3081 Staff, All rights reserved.
 */

#include "sim/Vector3.h"

Vector3::Vector3() {
    vec[0] = 0.0;
    vec[1] = 0.0;
    vec[2] = 0.0;
}

Vector3::Vector3(double x, double y, double z) {
    vec[0] = x;
    vec[1] = y;
    vec[2] = z;
}

Vector3 Vector3::operator*(double val) const {
    return Vector3(vec[0] * val, vec[1] * val, vec[2] * val);
}

Vector3 Vector3::operator/(double val) const {
    return Vector3(vec[0] / val, vec[1] / val, vec[2] / val);
}

Vector3 Vector3::operator+(const Vector3 v) const {
    return Vector3(vec[0] + v[0], vec[1] + v[1], vec[2] + v[2]);
}

Vector3 Vector3::operator-(const Vector3 v) const {
    return Vector3(vec[0] - v[0], vec[1] - v[1], vec[2] - v[2]);
}

double Vector3::Length() const {
    return std::sqrt(vec[0] * vec[0] + vec[1] * vec[1] + vec[2] * vec[2]);
}

Vector3 Vector3::Normalized() const {
    double l = Length();
    if (l < 0.0001) {
        return Vector3(1.0, 0.0, 0.0);
    }
    return (*this) / l;
}

double Vector3::Dot(Vector3 vec1, Vector3 vec2) {
    return (vec1[0] * vec2[0]) + (vec1[1] * vec2[1]) + (vec1[2] * vec2[2]);
}

double Vector3::GetDirectionRadians() const {
    double angle = atan2(vec[1], vec[0]);
    return (angle > 0 ? angle : 2 * M_PI + angle);
}
