#ifndef CONFIG_H
#define CONFIG_H

#include <string>

class MainConfiguration {
public:
    std::string imagemagickPath; 

    MainConfiguration();
    bool readConfiguration(std::string path); 
};

#endif