#ifndef DEVICES_H
#define DEVICES_H

#include "Device.h"

class Light : public Device {
private:
    std::string color;
    int illumination;

public:
    Light(const std::string& name, const std::string& color = "White", int illumination = 100)
        : Device(name, POWER_OFF), color(color), illumination(illumination) {}

    Light(const Light& other)
        : Device(other), color(other.color), illumination(other.illumination) {}

    virtual Device* clone() const { return new Light(*this); }
    virtual std::string getType() const { return "Light"; }

    void setColor(const std::string& c) { color = c; }
    void setIllumination(int i) { illumination = i; }
    std::string getColor() const { return color; }
    int getIllumination() const { return illumination; }

    virtual void printInfo() const {
        Device::printInfo();
        std::cout << "   -> Color: " << color << ", Illumination: " << illumination << "%" << std::endl;
    }
};

// Adapter Pattern: ChinaLight & ChinaLightAdapter
class ChinaLight {
private:
    std::string modelName;
    bool isPowered;

public:
    ChinaLight(const std::string& modelName) : modelName(modelName), isPowered(false) {}

    void turnOnChinaWay() {
        isPowered = true;
        std::cout << "[ChinaLight] " << modelName << " -> turnOnChinaWay()" << std::endl;
    }

    void turnOffChinaWay() {
        isPowered = false;
        std::cout << "[ChinaLight] " << modelName << " -> turnOffChinaWay()" << std::endl;
    }

    std::string getChinaModel() const { return modelName; }
};

class ChinaLightAdapter : public Light {
private:
    ChinaLight* chinaLight;

public:
    ChinaLightAdapter(ChinaLight* cl, const std::string& color = "Warm White", int illumination = 80)
        : Light(cl->getChinaModel() + " (Adapter)", color, illumination), chinaLight(cl) {}

    ChinaLightAdapter(const ChinaLightAdapter& other)
        : Light(other), chinaLight(new ChinaLight(other.chinaLight->getChinaModel())) {}

    virtual ~ChinaLightAdapter() { delete chinaLight; }

    virtual void turnOn() {
        chinaLight->turnOnChinaWay();
        Device::turnOn();
    }

    virtual bool turnOff() {
        chinaLight->turnOffChinaWay();
        return Device::turnOff();
    }

    virtual Device* clone() const { return new ChinaLightAdapter(*this); }
    virtual std::string getType() const { return "Light (China Adapter)"; }
};

class Camera : public Device {
private:
    bool motionDetection;
    int fps;
    bool nightVision;

public:
    Camera(const std::string& name, bool motionDetection = true, int fps = 30, bool nightVision = true)
        : Device(name, POWER_ON), motionDetection(motionDetection), fps(fps), nightVision(nightVision) {}

    Camera(const Camera& other)
        : Device(other), motionDetection(other.motionDetection), fps(other.fps), nightVision(other.nightVision) {}

    virtual Device* clone() const { return new Camera(*this); }
    virtual std::string getType() const { return "Camera"; }

    virtual void printInfo() const {
        Device::printInfo();
        std::cout << "   -> Motion: " << (motionDetection ? "ON" : "OFF")
                  << ", FPS: " << fps
                  << ", Night Vision: " << (nightVision ? "YES" : "NO") << std::endl;
    }
};

class TV : public Device {
public:
    TV(const std::string& name) : Device(name, POWER_OFF) {}
    TV(const TV& other) : Device(other) {}
    virtual std::string getType() const { return "TV"; }
};

class SamsungTV : public TV {
public:
    SamsungTV(const std::string& model = "Samsung Smart TV") : TV(model) {}
    SamsungTV(const SamsungTV& other) : TV(other) {}
    virtual Device* clone() const { return new SamsungTV(*this); }
    virtual std::string getType() const { return "TV (Samsung)"; }
};

class LGTV : public TV {
public:
    LGTV(const std::string& model = "LG OLED TV") : TV(model) {}
    LGTV(const LGTV& other) : TV(other) {}
    virtual Device* clone() const { return new LGTV(*this); }
    virtual std::string getType() const { return "TV (LG)"; }
};

class SmokeDetector : public Device {
public:
    SmokeDetector(const std::string& name = "Smoke Detector") : Device(name, POWER_ON) {}
    SmokeDetector(const SmokeDetector& other) : Device(other) {}

    virtual bool turnOff() {
        std::cout << "[WARNING] Smoke Detector is critical and cannot be turned off!" << std::endl;
        return false;
    }

    virtual Device* clone() const { return new SmokeDetector(*this); }
    virtual std::string getType() const { return "SmokeDetector"; }
};

class GasDetector : public Device {
public:
    GasDetector(const std::string& name = "Gas Detector") : Device(name, POWER_ON) {}
    GasDetector(const GasDetector& other) : Device(other) {}

    virtual bool turnOff() {
        std::cout << "[WARNING] Gas Detector is critical and cannot be turned off!" << std::endl;
        return false;
    }

    virtual Device* clone() const { return new GasDetector(*this); }
    virtual std::string getType() const { return "GasDetector"; }
};

class Alarm : public Device {
private:
    static Alarm* instance;

    Alarm() : Device("MSH Main Alarm", POWER_ON) {}
    Alarm(const Alarm&);
    Alarm& operator=(const Alarm&);

public:
    static Alarm* getInstance() {
        if (instance == 0) instance = new Alarm();
        return instance;
    }

    virtual Device* clone() const {
        std::cout << "[ERROR] Alarm is a Singleton and cannot be cloned!" << std::endl;
        return 0;
    }

    virtual bool turnOff() {
        std::cout << "[WARNING] Alarm is critical and cannot be turned off!" << std::endl;
        return false;
    }

    virtual std::string getType() const { return "Alarm (Singleton)"; }
};

Alarm* Alarm::instance = 0;

class MusicSystem : public Device {
public:
    MusicSystem(const std::string& name = "Music System") : Device(name, POWER_OFF) {}
    MusicSystem(const MusicSystem& other) : Device(other) {}
    virtual Device* clone() const { return new MusicSystem(*this); }
    virtual std::string getType() const { return "MusicSystem"; }
};

#endif