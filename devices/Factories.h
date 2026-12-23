#ifndef FACTORIES_H
#define FACTORIES_H

#include "Devices.h"
#include <utility>

class TVFactory {
public:
    static TV* createTV(const std::string& brand, const std::string& model = "") {
        if (brand == "Samsung" || brand == "samsung") {
            return new SamsungTV(model.empty() ? "Samsung QLED TV" : model);
        } else if (brand == "LG" || brand == "lg") {
            return new LGTV(model.empty() ? "LG OLED TV" : model);
        }
        return 0;
    }
};

class AbstractDetectorFactory {
public:
    virtual ~AbstractDetectorFactory() {}
    virtual SmokeDetector* createSmokeDetector(const std::string& name) = 0;
    virtual GasDetector* createGasDetector(const std::string& name) = 0;

    std::pair<SmokeDetector*, GasDetector*> createDetectorPair(const std::string& baseName) {
        return std::make_pair(
            createSmokeDetector(baseName + " Smoke"),
            createGasDetector(baseName + " Gas")
        );
    }
};

class StandardDetectorFactory : public AbstractDetectorFactory {
public:
    virtual SmokeDetector* createSmokeDetector(const std::string& name) {
        return new SmokeDetector(name);
    }

    virtual GasDetector* createGasDetector(const std::string& name) {
        return new GasDetector(name);
    }
};

#endif