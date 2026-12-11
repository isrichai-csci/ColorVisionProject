#include "config.h"
#include <fstream>

#define IMAGEMAGICK_LEN 17 // field 17 characters long

// Worst ever implementation but it will suffice 
bool MainConfiguration::readConfiguration(std::string path) {
    std::ifstream file(path); 
    if (!file) return false;
    std::string line;
    while (std::getline(file, line)) {
        if (line.substr(0, IMAGEMAGICK_LEN) == "imagemagick_path:") {
            imagemagickPath = line.substr(IMAGEMAGICK_LEN); 
            imagemagickPath.erase(0, imagemagickPath.find_first_not_of(' '));
            imagemagickPath.erase(imagemagickPath.find_last_not_of(' ') + 1); 
            continue;
        }
    }
    return true;
} 

MainConfiguration::MainConfiguration() : imagemagickPath{""} {}