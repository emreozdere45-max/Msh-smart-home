// ============================================================
// EmergencySequence.h — TEMPLATE METHOD PATTERN
// Kisi 3: Emre
//
// Iki acil durum sekansinin ortak iskeleti:
//
//   DetectionSequence (REQ14-16, Senaryo Adim 25)
//     -> KESILEBILIR: Kullanici alarm suresinde Enter basarsa durur.
//     -> Basmazsa: isiklar flash -> itfaiye cagrilir.
//
//   SecuritySequence (REQ13, Senaryo Adim 26)
//     -> KESILEMEZ: Chain of Responsibility kullanir.
//     -> Alarm -> Isiklar -> Polis
//
// Template Method: execute() ortak adimlari cagrir,
// alt siniflar farkli davranisi doldurur.
// ============================================================

#ifndef EMERGENCY_SEQUENCE_H
#define EMERGENCY_SEQUENCE_H

#include "../devices/Devices.h"
#include <iostream>
#include <vector>
#include <string>

#if defined(__linux__) || defined(__APPLE__)
#include <unistd.h>
#include <sys/select.h>
#define SLEEP_SEC(s) sleep(s)
#define PLATFORM_LINUX 1
#else
#include <windows.h>
#include <conio.h>
#define SLEEP_SEC(s) Sleep((s) * 1000)
#define PLATFORM_LINUX 0
#endif

// ---- Abstract Base: Template Method ----
class EmergencySequence {
public:
    virtual ~EmergencySequence() {}

    // ======== TEMPLATE METHOD ========
    // Alt siniflar bu adimlari override eder,
    // ama siralama hep ayni kalir.
    void execute(std::vector<Device*>& devices) {
        printHeader();

        bool acknowledged = alarmPhase(devices);

        if (acknowledged && isInterruptible()) {
            std::cout << "[" << getName()
                      << "] User acknowledged. Sequence stopped."
                      << std::endl;
            cleanup();
            printFooter("ACKNOWLEDGED");
            return;
        }

        escalationPhase(devices);
        finalPhase(devices);
        cleanup();
        printFooter("COMPLETED");
    }

protected:
    // --- Alt siniflar bunlari doldurur ---
    virtual std::string getName() const = 0;
    virtual bool isInterruptible() const = 0;
    virtual bool alarmPhase(std::vector<Device*>& devices) = 0;
    virtual void escalationPhase(std::vector<Device*>& devices) = 0;
    virtual void finalPhase(std::vector<Device*>& devices) = 0;
    virtual void cleanup() = 0;

    // --- Yardimci: Kullanicidan tus bekle (timeout ile) ---
    bool waitForAcknowledge(int seconds) {
        std::cout << "  >> Press any key within " << seconds
                  << "s to acknowledge..." << std::endl;

#if PLATFORM_LINUX
        // Linux/Mac: select() ile stdin'de bekle
        fd_set fds;
        struct timeval tv;
        FD_ZERO(&fds);
        FD_SET(0, &fds);
        tv.tv_sec = seconds;
        tv.tv_usec = 0;

        int result = select(1, &fds, 0, 0, &tv);
        if (result > 0) {
            char buf[64];
            int n = read(0, buf, sizeof(buf));
            if (n > 0) {
                return true;
            }
            return false;
        }
        return false;
#else
        // Windows: _kbhit() ile 100ms arayla kontrol
        for (int i = 0; i < seconds * 10; ++i) {
            if (_kbhit()) {
                _getch();  // tusu tüket
                return true;
            }
            Sleep(100);
        }
        return false;
#endif
    }

private:
    void printHeader() {
        std::cout << std::endl;
        std::cout << "========================================" << std::endl;
        std::cout << " " << getName() << " ACTIVATED" << std::endl;
        std::cout << "========================================" << std::endl;
    }

    void printFooter(const std::string& status) {
        std::cout << "========================================" << std::endl;
        std::cout << " " << getName() << " " << status << std::endl;
        std::cout << "========================================" << std::endl;
        std::cout << std::endl;
    }
};

// ============================================================
// DetectionSequence — KESILEBILIR (REQ14-16, Senaryo Adim 25)
//
// Duman/Gaz algilandi:
//   1. Alarm calinir (N saniye)
//   2. Kullanici Enter basarsa -> durur
//   3. Basmazsa -> isiklar 1sn arayla yanip soner
//   4. Hala cevap yok -> itfaiye cagrilir
// ============================================================

class DetectionSequence : public EmergencySequence {
private:
    int alarmDuration;
    int flashCount;
    bool flashAcknowledged;

public:
    DetectionSequence(int alarmSec, int flashes)
        : alarmDuration(alarmSec), flashCount(flashes), flashAcknowledged(false) {}

protected:
    std::string getName() const { return "DETECTION SYSTEM"; }
    bool isInterruptible() const { return true; }

    bool alarmPhase(std::vector<Device*>& devices) {
        Alarm* alarm = Alarm::getInstance();
        std::cout << "[Detection] Smoke/Gas detected! "
                  << alarm->getName() << " ON for "
                  << alarmDuration << " seconds." << std::endl;
        return waitForAcknowledge(alarmDuration);
    }

    void escalationPhase(std::vector<Device*>& devices) {
        std::cout << "[Detection] No response! Lights flashing..." << std::endl;

        // Calisan isiklari bul, eski durumlarini sakla
        std::vector<Light*> lights;
        std::vector<bool> wasOn;
        for (size_t i = 0; i < devices.size(); ++i) {
            Light* light = dynamic_cast<Light*>(devices[i]);
            if (light != 0 && light->getOperationMode() == MODE_ACTIVE) {
                lights.push_back(light);
                wasOn.push_back(light->getPowerState() == POWER_ON);
            }
        }

        // 1 saniye arayla yak/sondur, her saniye tus kontrol et
        flashAcknowledged = false;
        for (int i = 0; i < flashCount * 2 && !flashAcknowledged; ++i) {
            bool on = (i % 2 == 0);
            for (size_t j = 0; j < lights.size(); ++j) {
                if (on) lights[j]->turnOn(); else lights[j]->turnOff();
            }
            std::cout << (on ? "  ** Lights ON  **" : "  ** Lights OFF **") << std::endl;
            flashAcknowledged = waitForAcknowledge(1);
        }

        // Isiklari eski haline getir
        for (size_t j = 0; j < lights.size(); ++j) {
            if (wasOn[j]) lights[j]->turnOn(); else lights[j]->turnOff();
        }
    }

    void finalPhase(std::vector<Device*>&) {
        if (flashAcknowledged) {
            std::cout << "[Detection] User acknowledged. Fire Station not called." << std::endl;
        } else {
            std::cout << "A call is placed to Fire Station." << std::endl;
        }
    }

    void cleanup() {
        std::cout << "[Detection] Alarm deactivated." << std::endl;
    }
};

#endif
