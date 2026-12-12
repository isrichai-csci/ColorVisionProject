#ifndef VECTORS_H
#define VECTORS_H

// I think OOP is an affront to all things good but I'll play along

class ThreeVector {
protected:
    double x;
    double y;
    double z;
public: 
    ThreeVector(); 
    ThreeVector(double x, double y, double z);

    auto operator<=> (const ThreeVector&) const = default;

    void normalize(); 
    void normalize(double max);
    template <typename T>
    T transform(const ThreeVector matrix[3]) const; 
        // I LOVE polymorphism!! T returned since transformation may change
        // semantics of the type. (e.g. XYZValue -> RGBValue). This cannot
        // return a ThreeVector without defined copy constructors for the
        // general ThreeVector -> Derived in all derived classes, 
        // so templating is used instead. 
    void fmap(double (*fun) (double)); // They say Haskell changes the way you write code
};

class RGBValue : public ThreeVector {
public:
    using ThreeVector::ThreeVector; // Inherit default / parameterized constructors
    double r() const; 
    double g() const; 
    double b() const; 
};

class XYZValue : public ThreeVector {
public:
    using ThreeVector::ThreeVector;
    double x() const; 
    double y() const; 
    double z() const; 
};

class LMSValue : public ThreeVector {
public:
    using ThreeVector::ThreeVector;
    double l() const; 
    double m() const; 
    double s() const; 
};

// I HATE LINKERS!!!
template <typename T>
T ThreeVector::transform(const ThreeVector matrix[3]) const {
    return T(
        x * matrix[0].x + y * matrix[0].y + z * matrix[0].z,
        x * matrix[1].y + y * matrix[1].y + z * matrix[1].z,
        x * matrix[2].z + y * matrix[2].y + z * matrix[2].z
    );
}

#endif