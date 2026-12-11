#ifndef COLOR_H
#define COLOR_H

#include "vectors.h"

// using namespace std; <//3  

// To-do: Base class of RGB, XYZ, LMS with common methods like sum(), normalize(), and 
// basic vector manipulation. Not necessary at this point in time but something to consider. 

struct RGBTuple {
    RGBValue left;
    RGBValue right;
};

XYZValue rgbToXYZ(RGBValue color);

double deuteranopiaScore(XYZValue lColor, XYZValue rColor);

#endif