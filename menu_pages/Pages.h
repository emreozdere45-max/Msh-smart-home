#ifndef PAGES_H
#define PAGES_H

#include <iostream>

inline void showManual() {
    std::cout << "=== MANUAL ===" << std::endl;
    std::cout << "1: Show the home status" << std::endl;
    std::cout << "2: Add a device" << std::endl;
    std::cout << "3: Remove a device" << std::endl;
    std::cout << "4: Power on a device" << std::endl;
    std::cout << "5: Power off a device" << std::endl;
    std::cout << "6: Change the mode" << std::endl;
    std::cout << "7: Change the state" << std::endl;
    std::cout << "8: Show this manual" << std::endl;
    std::cout << "9: Show the about page" << std::endl;
    std::cout << "10: Shut down the system" << std::endl;
}

inline void showAbout() {
    std::cout << "=== ABOUT ===" << std::endl;
    std::cout << "My Sweet Home (MSH) v1.0" << std::endl;
    std::cout << "Team: The Singletons" << std::endl;
    std::cout << "Ahmad, Sogand, Emre, Furkan, Parsa" << std::endl;
}

inline void showShutdown() {
    std::cout << "MSH is shutting down. Goodbye!" << std::endl;
}

#endif