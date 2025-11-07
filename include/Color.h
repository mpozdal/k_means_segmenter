#pragma once

#include <cmath>

struct Color {
    double r, g, b;

    Color() : r(0), g(0), b(0) {}
    Color(double val_r, double val_g, double val_b) : r(val_r), g(val_g), b(val_b) {}

    Color operator+(const Color& other) const {
        return {r + other.r, g + other.g, b + other.b};
    }

    Color& operator+=(const Color& other) {
        r += other.r; g += other.g; b += other.b;

        return *this;
    }

    Color operator/(double val) const {
        if (val == 0) return {0, 0, 0};

        return {r / val, g / val, b / val};
    }
};

inline double calculateDistance(const Color& p1, const Color& p2) {
    double dr = p1.r - p2.r;
    double dg = p1.g - p2.g;
    double db = p1.b - p2.b;

    return dr * dr + dg * dg + db * db;
}
