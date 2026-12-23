#ifndef HOME_STATUS_H
#define HOME_STATUS_H

#include "../devices/Devices.h"
#include <iostream>
#include <string>
#include <vector>

inline void printCategory(const std::string& word, const std::vector<Device*>& devices) {
    bool on = false;
    for (size_t i = 0; i < devices.size(); ++i) {
        if (devices[i]->getType().find(word) != std::string::npos &&
            devices[i]->getPowerState() == POWER_ON) {
            on = true;
        }
    }
    std::cout << word << ": " << (on ? "ON" : "OFF") << std::endl;
}

inline void showHomeStatus(const std::string& mode, const std::string& state,
                           const std::vector<Device*>& devices) {
    std::cout << "=== HOME STATUS ===" << std::endl;
    std::cout << "Mode: " << mode << ", State: " << state << std::endl;
    printCategory("Light", devices);
    printCategory("Camera", devices);
    printCategory("Detector", devices);
    printCategory("TV", devices);
    printCategory("Music", devices);
    std::cout << "--- Devices ---" << std::endl;
    for (size_t i = 0; i < devices.size(); ++i) {
        devices[i]->printInfo();
    }
}

#endif