#include "Vectors.h"

ThreeVector::ThreeVector() : x{0}, y{0}, z{0} {}
ThreeVector::ThreeVector(double x_n, double y_n, double z_n) : x{x_n}, y{y_n}, z{z_n} {}

void ThreeVector::normalize() {
    double sum = x + y + z;
    if (sum == 0) return;
    x /= sum;
    y /= sum;
    z /= sum;
}
void ThreeVector::normalize(double max) {
    if (max == 0) return;
    x /= max; 
    y /= max;
    z /= max; 
}

// template <typename T>
// T ThreeVector::transform(const ThreeVector matrix[3]) const {
//     return T(
//         x * matrix[0].x + y * matrix[1].x + z * matrix[2].x,
//         x * matrix[0].y + y * matrix[1].y + z * matrix[2].y,
//         x * matrix[0].z + y * matrix[1].z + z * matrix[2].z
//     );
//     // Apparently ANY instances of the same class have accessible private fields to methods
// }

void ThreeVector::fmap(double (*fun) (double)) {
    x = fun(x);
    y = fun(y);
    z = fun(z);
}

double RGBValue::r() const { return x; }
double RGBValue::g() const { return y; }
double RGBValue::b() const { return z; }

double XYZValue::x() const { return ThreeVector::x; }
double XYZValue::y() const { return ThreeVector::y; }
double XYZValue::z() const { return ThreeVector::z; }
// Name collision

double LMSValue::l() const { return x; }
double LMSValue::m() const { return y; }
double LMSValue::s() const { return z; }