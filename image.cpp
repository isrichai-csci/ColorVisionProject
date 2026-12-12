#include <fstream>
#include <set>
#include <Magick++.h>
#include <iostream>

#include "image.h"
#include "vectors.h"
#include "color.h"

#define EDGE_TOLERANCE 0.00 * QuantumRange

using Magick::Quantum;

void analyzeImage(std::string path, std::string outputPath, std::string outputImage, std::string flagColor, char** argv) {
    Magick::InitializeMagick(*argv); 

    Magick::Image image(path);
    if (image.colorSpace() != Magick::sRGBColorspace) image.colorSpace(Magick::sRGBColorspace);
    image.alpha(false);

    Magick::Image difference = image;
    difference.morphology(
        Magick::EdgeMorphology,
        "Square:1"
    ); // Filters out edges and antialiasing
    difference.alpha(false);


    image.quantizeDither(false);
    image.quantizeColors(30);
    image.quantize();

    std::ofstream outputFile(outputPath.c_str());
    outputFile << "Flagged Color Combinations: \n";

    const size_t width = image.columns();
    const size_t height = image.rows();
    const size_t channels = image.channels();

    Magick::Quantum* imageBuffer = image.getPixels(0, 0, width, height);
    Magick::Quantum* diffBuffer = difference.getPixels(0, 0, width, height);
    difference.write("diff.png");

    std::cout << "Reading image colors...\n";
    std::set<RGBValue> imageColors;
    for (int i = 0, j = 0; i < channels * width * height; i += channels, j += 3) {
        if (diffBuffer[j] > EDGE_TOLERANCE
            || diffBuffer[j + 1] > EDGE_TOLERANCE
            || diffBuffer[j + 2] > EDGE_TOLERANCE
        ) continue; // Reject edges (likely antialiasing) from being included in the color set.
        imageColors.emplace(
            imageBuffer[i], 
            imageBuffer[i + 1], 
            imageBuffer[i + 2]
        );
    }

    std::cout << "Color count: " << imageColors.size() << "\nGenerating cartesian product...\n";
    std::set<std::set<RGBValue>> cartesianColors;
    for (const RGBValue& lColor : imageColors) {
        for (const RGBValue& rColor : imageColors) {
            if (lColor == rColor) continue;
            cartesianColors.insert(std::set<RGBValue> {lColor, rColor});
        }
    }

    std::cout << "Matching colors...\n";
    std::set<RGBValue> badColors;
    for (const std::set<RGBValue>& colorSet : cartesianColors) {
        int i = 0;
        RGBValue colorTuple[2];
        for (RGBValue color : colorSet) {
            colorTuple[i] = color;
            i++;
        }

        //std::cout << colorTuple[0].r() << " " << colorTuple[1].r() << "\n";
        RGBValue normalizedTuple[2] = { colorTuple[0], colorTuple[1] };
        normalizedTuple[0].normalize(QuantumRange);
        normalizedTuple[1].normalize(QuantumRange);

        if (deuteranopiaScore(rgbToXYZ(normalizedTuple[0]), rgbToXYZ(normalizedTuple[1])) < 0.01) {
            outputFile 
                << "r: " << normalizedTuple[0].r() * 255 
                << ", g: " << normalizedTuple[0].g() * 255 
                << ", b: " << normalizedTuple[0].b() * 255;
            badColors.insert(colorTuple[0]);
            outputFile 
                << " and r: " << normalizedTuple[1].r() * 255 
                << ", g: " << normalizedTuple[1].g() * 255 
                << ", b: " << normalizedTuple[1].b() * 255 << "\n";
            badColors.insert(colorTuple[1]);
        }

    }

    std::cout << "Writing colors...\n"; 
    Magick::Color replacement(flagColor);
    image.alpha(true); // Reenable alpha channel for color replacements
    image.colorFuzz(QuantumRange * 0.001); // Let colors be recognized 
    for (RGBValue color : badColors) {
        image.opaque(
            Magick::Color(Quantum (color.r()), Quantum (color.g()), Quantum (color.b())), 
            replacement
        );
    }

    image.write(outputImage);
}