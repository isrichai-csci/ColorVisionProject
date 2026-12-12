#include <iostream>
#include <cstdint> // For exact integer widths. 
#include <fstream>
#include <vector>
#include <optional> // It's just sensical code paradigm
#include <cmath>

#include "color.h"
#include "image.h"

std::optional<unsigned int> hexToInt(std::string hexadecimal);

template <typename T>
T numberToFields(unsigned int num);

std::vector<std::optional<RGBTuple>> parseFile(std::istream& file);


int main(int argc, char** argv) {
    std::string inputFilename;
    std::string outputFilename;
    std::string outputImage;
    std::string flagColor; 
    std::cout << "Specify an input image to read: ";
    std::getline(std::cin, inputFilename);
    std::cout << "Specify an output txt to write: ";
    std::getline(std::cin, outputFilename);
    std::cout << "Specify an output image to write: ";
    std::getline(std::cin, outputImage);
    std::cout << "Specify a flag color (format as \"#rrggbbaa\"). Defaults to #ff00ff: ";
    std::getline(std::cin, flagColor);
    if (flagColor == "") flagColor = "#ff00ff";


    analyzeImage(inputFilename, outputFilename, outputImage, flagColor, argv);

    std::cout << "Problem colors written to " << outputFilename << ".";

    return 0;
}

std::optional<unsigned int> hexToInt(std::string hexadecimal) {
    unsigned int buffer = 0;
    for (int i = 0; i < hexadecimal.length(); i++) { 
        char character = hexadecimal[i];
        if (character <= '9' && character >= '0') { 
            buffer += (character - '0') * std::pow(16, i); 
        } else if (character <= 'F' && character >= 'A') { 
            buffer += (10 + character - 'A') * std::pow(16, i);
        } else {
            return std::nullopt;
        }
    }
    return buffer; 
}

// Todo: support more than basic RGB in the future, so this templated 3 field int-to-struct builder will suffice.
// Unfortunately reinterpret_casting the integer to the struct itself is UB! 
template <typename T> 
T numberToFields(unsigned int num) {
    return T (
        (num & 0xFF0000) >> 16, 
        (num & 0x00FF00) >> 8, 
        (num & 0x0000FF)
    );
}

std::vector<std::optional<RGBTuple>> parseFile(std::istream& file) {
    std::string line; 
    std::vector<std::optional<RGBTuple>> values;
    while (std::getline(file, line)) {
        std::string lLine = line.substr(0, 6);
        std::string rLine = line.substr(7, 6);
        std::optional<int> lValue = hexToInt(lLine);
        std::optional<int> rValue = hexToInt(rLine);
        
        if (lValue == std::nullopt || rValue == std::nullopt) values.push_back(std::nullopt);
        else values.push_back(RGBTuple {
            numberToFields<RGBValue>(*lValue),
            numberToFields<RGBValue>(*rValue)
        });
    }
    return values;
}

