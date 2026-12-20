#include "Factories.h"
#include <vector>

int main() {
    std::vector<Device*> devices;

    // Prototype
    Light* l1 = new Light("Philips Hue", "Warm", 90);
    devices.push_back(l1);
    devices.push_back(l1->clone());
    devices.push_back(l1->clone());

    // Factory Method
    devices.push_back(TVFactory::createTV("Samsung"));

    // Abstract Factory
    StandardDetectorFactory detFactory;
    std::pair<SmokeDetector*, GasDetector*> pair = detFactory.createDetectorPair("Kitchen");
    devices.push_back(pair.first);
    devices.push_back(pair.second);

    // Adapter
    ChinaLight* rawChina = new ChinaLight("Xiaomi-CN");
    ChinaLightAdapter* chinaAdapter = new ChinaLightAdapter(rawChina);
    chinaAdapter->turnOn();
    devices.push_back(chinaAdapter);

    // Camera & Music
    devices.push_back(new Camera("Hikvision", true, 60, true));
    devices.push_back(new MusicSystem("Sony Hi-Fi"));

    // Singleton
    Alarm* alarm = Alarm::getInstance();
    alarm->turnOff();
    devices.push_back(alarm);

    std::cout << "\n=== REGISTERED DEVICES ===" << std::endl;
    for (size_t i = 0; i < devices.size(); ++i) {
        devices[i]->printInfo();
    }

    for (size_t i = 0; i < devices.size(); ++i) {
        if (devices[i] != alarm) delete devices[i];
    }

    return 0;
}