// ============================================================
// SecurityChain.h — CHAIN OF RESPONSIBILITY PATTERN (REQ13)
// Kisi 3: Emre
//
// Guvenlik sekansinda her adim siradakine otomatik gecer:
//   Alarm -> Isiklar Ac -> Polis Cagir
//
// Her handler isini yapip chain'deki bir sonrakine devreder.
// ============================================================

#ifndef SECURITY_CHAIN_H
#define SECURITY_CHAIN_H

#include "../devices/Device.h"
#include "../devices/Devices.h"
#include <iostream>
#include <vector>

#if defined(__linux__) || defined(__APPLE__)
#include <unistd.h>
#define SLEEP_SEC(s) sleep(s)
#else
#include <windows.h>
#define SLEEP_SEC(s) Sleep((s) * 1000)
#endif

// ---- Abstract Handler ----
class SecurityHandler {
protected:
    SecurityHandler* nextHandler;
    int durationSec;

public:
    SecurityHandler(int duration)
        : nextHandler(0), durationSec(duration) {}

    virtual ~SecurityHandler() {}

    // Zincirleme kurulum: a->setNext(b)->setNext(c)
    SecurityHandler* setNext(SecurityHandler* handler) {
        nextHandler = handler;
        return handler;
    }

    // Handle: kendi isini yap, sonra siradakine devret
    void handle(std::vector<Device*>& devices) {
        process(devices);
        if (nextHandler != 0) {
            nextHandler->handle(devices);
        }
    }

    virtual void process(std::vector<Device*>& devices) = 0;
};

// ---- Concrete Handler 1: Alarm ----
// Singleton Alarm cihazini aktive eder, belirli sure calar.
class ChainAlarmHandler : public SecurityHandler {
public:
    ChainAlarmHandler(int duration) : SecurityHandler(duration) {}

    void process(std::vector<Device*>& devices) {
        Alarm* alarm = Alarm::getInstance();
        std::cout << "[Chain-1] " << alarm->getName()
                  << " activated for " << durationSec
                  << " seconds." << std::endl;
        SLEEP_SEC(durationSec);
        std::cout << "[Chain-1] Alarm phase done." << std::endl;
    }
};

// ---- Concrete Handler 2: Isiklari Ac ----
// Tum Light cihazlarini belirli sure boyunca yakar.
class ChainLightHandler : public SecurityHandler {
public:
    ChainLightHandler(int duration) : SecurityHandler(duration) {}

    void process(std::vector<Device*>& devices) {
        std::cout << "[Chain-2] Turning on all lights for "
                  << durationSec << " seconds." << std::endl;

        for (size_t i = 0; i < devices.size(); ++i) {
            std::string type = devices[i]->getType();
            if (type == "Light" || type == "Light (China Adapter)") {
                // Sadece ACTIVE olan isiklari yak
                if (devices[i]->getOperationMode() == MODE_ACTIVE) {
                    devices[i]->turnOn();
                    std::cout << "  -> " << devices[i]->getName()
                              << " (ID:" << devices[i]->getId()
                              << ") ON" << std::endl;
                }
            }
        }

        SLEEP_SEC(durationSec);
        std::cout << "[Chain-2] Light phase done." << std::endl;
    }
};

// ---- Concrete Handler 3: Polis Cagir ----
// Zincirin son halkasi: polisi arar.
class ChainCallPoliceHandler : public SecurityHandler {
public:
    ChainCallPoliceHandler() : SecurityHandler(0) {}

    void process(std::vector<Device*>& devices) {
        std::cout << "A call is placed to Police." << std::endl;
    }
};

#endif
