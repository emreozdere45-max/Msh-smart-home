// ============================================================
// SecurityChain.h - CHAIN OF RESPONSIBILITY PATTERN (REQ13)
// Kisi 4: Furkan (ilk taslak: Emre)
//
// Zincir: AlarmHandler -> LightsHandler -> PoliceHandler
// Her halka kendi isini yapar, sonra siradakine devreder.
// ============================================================

#ifndef SECURITY_CHAIN_H
#define SECURITY_CHAIN_H

#include "../devices/Devices.h"
#include "../observer_detection/EmergencySequence.h" // SLEEP_SEC
#include <iostream>
#include <vector>

// ---- Abstract Handler ----
class SecurityHandler {
private:
    SecurityHandler* next;

public:
    SecurityHandler() : next(0) {}
    virtual ~SecurityHandler() {}

    void setNext(SecurityHandler* handler) { next = handler; }

    // Once kendi isini yap, sonra siradakine devret
    void handle(std::vector<Device*>& devices) {
        process(devices);
        if (next != 0) next->handle(devices);
    }

protected:
    virtual void process(std::vector<Device*>& devices) = 0;
};

// ---- 1. halka: Alarm calar ----
class AlarmHandler : public SecurityHandler {
private:
    int seconds;

public:
    AlarmHandler(int sec) : seconds(sec) {}

protected:
    void process(std::vector<Device*>&) {
        Alarm* alarm = Alarm::getInstance(); // Singleton
        alarm->setData("RINGING");
        std::cout << "[1/3] Alarm is ON for " << seconds << " seconds." << std::endl;
        SLEEP_SEC(seconds);
        alarm->setData("OK");
        std::cout << "[1/3] Alarm stopped." << std::endl;
    }
};

// ---- 2. halka: Isiklar yanar, sure bitince eski haline doner ----
class LightsHandler : public SecurityHandler {
private:
    int seconds;

public:
    LightsHandler(int sec) : seconds(sec) {}

protected:
    void process(std::vector<Device*>& devices) {
        std::vector<Device*> turnedOn; // sadece bizim yaktiklarimiz

        std::cout << "[2/3] Lights are ON for " << seconds << " seconds." << std::endl;
        for (size_t i = 0; i < devices.size(); ++i) {
            // Silinen lamba zaten listede yok (LLR47).
            // ChinaLightAdapter da Light'tan turedigi icin dahil olur.
            Light* light = dynamic_cast<Light*>(devices[i]);
            if (light == 0) continue;

            if (light->getOperationMode() == MODE_INACTIVE) {
                std::cout << "  -> " << light->getName() << " skipped (broken)" << std::endl;
                continue;
            }
            if (light->getPowerState() == POWER_OFF) {
                light->turnOn();
                turnedOn.push_back(light);
            }
            std::cout << "  -> " << light->getName() << " ON" << std::endl;
        }

        SLEEP_SEC(seconds);

        // Onceden acik olan isiklara dokunma
        for (size_t i = 0; i < turnedOn.size(); ++i) turnedOn[i]->turnOff();
        std::cout << "[2/3] Lights returned to previous state." << std::endl;
    }
};

// ---- 3. halka: Polis aranir ----
class PoliceHandler : public SecurityHandler {
protected:
    void process(std::vector<Device*>&) {
        std::cout << "[3/3] A call is placed to Police." << std::endl;
    }
};

#endif
