// ============================================================
// SecuritySystem.h (REQ13, Senaryo Adim 26)
// Kisi 4: Furkan (ilk taslak: Emre)
//
// SecuritySequence : TEMPLATE METHOD - KESILEMEZ sekans
// SecuritySystem   : guvenlik acik/kapali + hareket kontrolu
// ============================================================

#ifndef SECURITY_SYSTEM_H
#define SECURITY_SYSTEM_H

#include "SecurityChain.h"
#include <string>

// EmergencySequence iskeletini Emre yazdi (Template Method).
// Burada sadece guvenlige ozel adimlari dolduruyoruz.
class SecuritySequence : public EmergencySequence {
private:
    AlarmHandler alarm;
    LightsHandler lights;
    PoliceHandler police;

public:
    SecuritySequence(int alarmSec, int lightSec) : alarm(alarmSec), lights(lightSec) {
        alarm.setNext(&lights);   // alarm -> isiklar
        lights.setNext(&police);  // isiklar -> polis
    }

protected:
    std::string getName() const { return "SECURITY SYSTEM"; }
    bool isInterruptible() const { return false; }

    // Kullanicidan onay beklenmez, sekans kesilemez
    bool alarmPhase(std::vector<Device*>&) { return false; }

    // Zinciri baslat: alarm -> isiklar -> polis
    void escalationPhase(std::vector<Device*>& devices) { alarm.handle(devices); }

    // Polisi zincirin son halkasi aradi
    void finalPhase(std::vector<Device*>&) {}

    void cleanup() { std::cout << "[Security] System back to normal." << std::endl; }

private:
    // Zincir kendi uyelerini isaret ettigi icin kopyalanamaz
    SecuritySequence(const SecuritySequence&);
    SecuritySequence& operator=(const SecuritySequence&);
};

// Menunun kullanacagi sinif:
//   SecuritySystem security;
//   security.onMotionDetected(camera, devices);
class SecuritySystem {
private:
    bool active;
    SecuritySequence sequence;

public:
    SecuritySystem(int alarmSec = 5, int lightSec = 5)
        : active(true), sequence(alarmSec, lightSec) {}

    void setActive(bool value) { active = value; }
    bool isActive() const { return active; }

    // Sekans calistiysa true doner
    bool onMotionDetected(const Camera* camera, std::vector<Device*>& devices) {
        if (!active) {
            std::cout << "[Security] Motion ignored: security is not active." << std::endl;
            return false;
        }
        if (camera == 0 || camera->getPowerState() == POWER_OFF ||
            camera->getOperationMode() == MODE_INACTIVE) {
            std::cout << "[Security] Motion ignored: camera is not working." << std::endl;
            return false;
        }
        std::cout << "[Security] Motion detected by " << camera->getName() << "!" << std::endl;
        sequence.execute(devices);
        return true;
    }
};

#endif
