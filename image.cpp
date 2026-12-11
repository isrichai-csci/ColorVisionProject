#include <fstream>
#include <set>
#include <Magick++.h>

#include "image.h"
#include "vectors.h"
#include "color.h"

using Magick::Quantum;

void analyzeImage(std::string path, std::string outputPath, char** argv) {
    Magick::InitializeMagick(*argv); 

    Magick::Image image(path);
    if (image.colorSpace() != Magick::sRGBColorspace) image.colorSpace(Magick::sRGBColorspace);
    image.alpha(true);

    std::ofstream outputFile(outputPath.c_str());
    outputFile << "Flagged Color Combinations: \n";

    const size_t width = image.columns();
    const size_t height = image.rows();
    const size_t channels = image.channels();

    Magick::Quantum* imageBuffer = image.getPixels(0, 0, image.columns(), image.rows());

    std::set<RGBValue> imageColors;
    for (int i = 0; i < channels * width * height; i += channels) {
        imageColors.insert(RGBValue(
            imageBuffer[i], 
            imageBuffer[i + 1], 
            imageBuffer[i + 2]
        ));
    }

    std::set<std::set<RGBValue>> cartesianColors;
    for (const RGBValue& lColor : imageColors) {
        for (const RGBValue& rColor : imageColors) {
            cartesianColors.insert(std::set<RGBValue> {lColor, rColor});
        }
    }

    std::set<RGBValue> badColors;
    for (const std::set<RGBValue>& colorSet : cartesianColors) {
        int i = 0;
        RGBValue colorTuple[2];
        for (RGBValue color : colorTuple) {
            colorTuple[i] = color;
            i++;
        }

        RGBValue normalizedTuple[2] = { colorTuple[0], colorTuple[1] };
        normalizedTuple[0].normalize(QuantumRange);
        normalizedTuple[1].normalize(QuantumRange);

        if (deuteranopiaScore(rgbToXYZ(normalizedTuple[0]), rgbToXYZ(normalizedTuple[1])) > 0.6) {
            outputFile 
                << "r: " << normalizedTuple[0].r() * 255 
                << ", g: " << normalizedTuple[0].g() * 255 
                << ", b: " << normalizedTuple[0].b();
            badColors.insert(colorTuple[0]);
            outputFile 
                << " and r: " << normalizedTuple[1].r() * 255 
                << ", g: " << normalizedTuple[1].g() * 255 
                << ", b: " << normalizedTuple[1].b();
            badColors.insert(colorTuple[1]);
        }

    }

    Magick::Color replacement("#FF00FF");
    for (RGBValue color : badColors) {
        image.opaque(
            Magick::Color(Quantum (color.r()), Quantum (color.g()), Quantum (color.b())), 
            replacement
        );
    }
}