#include <cmath>

// std::pow is slow and won't be optimized out. Rewriting is ugly. 
#define CUBED(x) x * x * x 

// sRGB definitions in terms of XYZ colorspace. 
#define SRGB_R_x 0.64
#define SRGB_R_y 0.33

#define SRGB_G_x 0.30
#define SRGB_G_y 0.60

#define SRGB_B_x 0.15
#define SRGB_B_y 0.06

// Unused. The white point of sRGB. The derived scaling factors from sRGB are defined as their own constants. 
#define SRGB_W_x 0.3127
#define SRGB_W_y 0.3290

// Derived from the white point of sRGB. 
#define SRGB_R_SF 0.21264
#define SRGB_G_SF 0.71517
#define SRGB_B_SF 0.07219

#include "color.h"

XYZValue rgbToXYZ(RGBValue color);

double linearizeSRGB(double nValue);

LMSValue xyzToLMS(XYZValue color);

double yToLightness(double Y);


// UNUSED:
// Derived from CIELAB L* formula. Measures the lightness of a color (proximity to black/white). 
// Assumes reference white point Yn = 1, which we do transform the RGB in accordance to. 
// L* ranges from 0 - 1 rather than 0 to 100 here. 
// Will be used to assign special weights to lightness.
double yToLightness(double Y) {
    if (Y > CUBED(6 / 29)) return 1.16 * std::cbrt(Y) - .16;
    else return 9.033 * Y;
}

double deuteranopiaScore(XYZValue lColor, XYZValue rColor) {
    LMSValue lColorLMS = xyzToLMS(lColor);
    LMSValue rColorLMS = xyzToLMS(rColor);
    return (lColorLMS.l() - rColorLMS.l()) * (lColorLMS.l() - rColorLMS.l()) 
         + (lColorLMS.s() - rColorLMS.s()) * (lColorLMS.s() - rColorLMS.s());
}

LMSValue xyzToLMS(XYZValue color) {
    // The matrix transformation involved is taken from Hunt-Pointer-Estevez.
    // Eventually this may be derived in code or another method may be used. 
    ThreeVector transformation[3] = {
        ThreeVector (
            0.38971,  0.68898, -0.07868
        ), 
        ThreeVector (
            -0.22981, 1.18340, 0.04641
        ), 
        ThreeVector ( 
            0,        0,       1
        )
    };
    // The transformation matrix is multiplied with XYZ to produce LMS.
    return color.transform<LMSValue>(transformation);
}


// Taken from the sRGB transfer function; linearizes sRGB into XYZ colorspace. 
double linearizeSRGB(double nValue) {
    if (nValue <= 0.04045) return nValue / 12.92;
    else return std::pow((nValue + 0.055) / 1.055, 2.4);
}

// Inverses the sRGB transfer function and then does a linear transformation to convert sRGB to CIE XYZ colorspace.
XYZValue rgbToXYZ(RGBValue color) {     

    // We inverse the transfer function. 
    color.fmap(linearizeSRGB);

    // We then apply a matrix transformation to transform the linear RGB to XYZ. 
    // The transformation matrix is defined below.
    XYZValue transformation[3] = {
        XYZValue(
            SRGB_R_x / SRGB_R_y * SRGB_R_SF,
            1 * SRGB_R_SF,
            (1 - SRGB_R_x - SRGB_R_y) / SRGB_R_y * SRGB_R_SF
        ), 
        XYZValue(
            SRGB_G_x / SRGB_G_y * SRGB_G_SF,
            1 * SRGB_G_SF,
            (1 - SRGB_G_x - SRGB_G_y) / SRGB_G_y * SRGB_G_SF
        ), 
        XYZValue(
            SRGB_B_x / SRGB_B_y * SRGB_B_SF,
            1 * SRGB_B_SF,
            (1 - SRGB_B_x - SRGB_B_y) / SRGB_B_y * SRGB_B_SF
        )
    }; // Declared as a XYZValue array for mathematical semantic reasons

    // The transformation matrix is multiplied with the linearized RGB to produce XYZ.
    return color.transform<XYZValue>(transformation);
}