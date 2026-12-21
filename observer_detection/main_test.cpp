// ============================================================
// main_test.cpp — Kisi 3 Test Dosyasi
// Emre — Observer & Detection System
//
// 3 Design Pattern'i test eder:
//   TEST 1: Observer Pattern     (Senaryo Adim 27)
//   TEST 2: Template Method      (Senaryo Adim 25 — Detection)
//   TEST 3: Template + Chain     (Senaryo Adim 26 — Security)
//
// Derleme:
//   cd observer_detection/build
//   cmake ..
//   make
//   ./msh_observer_test
// ============================================================

#include "Observer.h"
#include "EmergencySequence.h"
#include <iostream>
#include <vector>

// Test sureleri (demo icin kisa tutuldu)
// Gercek demo'da scenario degerlerine cevrilebilir:
//   ALARM_SEC=10, FLASH_CNT=5, SEC_ALARM=5, SEC_LIGHT=5
static const int TEST_ALARM_SEC  = 3;   // Detection alarm suresi
static const int TEST_FLASH_CNT  = 2;   // Detection flash sayisi
static const int TEST_SEC_ALARM  = 2;   // Security alarm suresi
static const int TEST_SEC_LIGHT  = 2;   // Security isik suresi

int main() {
    std::cout << "============================================" << std::endl;
    std::cout << "  MSH Smart Home — Person 3 Tests" << std::endl;
    std::cout << "  Observer + Template Method + Chain of Resp" << std::endl;
    std::cout << "============================================" << std::endl;

    // ==========================================
    // SETUP: Cihazlari olustur
    // (Entegrasyonda Ahmad'in kodundan gelecek)
    // ==========================================
    std::vector<Device*> devices;

    Light* light1  = new Light("Light 1", "White", 80);
    Light* light2  = new Light("Light 2", "White", 80);
    Light* light3  = new Light("Light 3", "Yellow", 60);
    Camera* cam1   = new Camera("Hikvision Cam", true, 24, true);

    devices.push_back(light1);
    devices.push_back(light2);
    devices.push_back(light3);
    devices.push_back(cam1);

    // ==========================================
    // TEST 1: OBSERVER PATTERN (Senaryo Adim 27)
    // Light 2 arizalaniyor -> SMS gonderilir
    // Light 2 statusu INACTIVE olur
    // ==========================================
    std::cout << std::endl;
    std::cout << "###################################" << std::endl;
    std::cout << "# TEST 1: OBSERVER PATTERN        #" << std::endl;
    std::cout << "# (Scenario Step 27)              #" << std::endl;
    std::cout << "###################################" << std::endl;
    std::cout << std::endl;

    // Bildirim yoneticisi olustur ve SMS secilsin
    NotificationManager notifMgr;
    notifMgr.setupDevice(light2, NOTIFY_SMS);

    std::cout << "Light 2 status BEFORE failure:" << std::endl;
    light2->printInfo();
    std::cout << std::endl;

    // Ariza tetikle
    std::cout << ">> Triggering Light 2 failure..." << std::endl;
    light2->triggerFailure();
    std::cout << std::endl;

    std::cout << "Light 2 status AFTER failure:" << std::endl;
    light2->printInfo();
    std::cout << std::endl;

    // ==========================================
    // TEST 2: DETECTION SEQUENCE (Senaryo Adim 25)
    // Template Method — KESILEBILIR
    //
    // Enter basarsan alarm durur.
    // Basmazsan: isiklar flash -> itfaiye cagrilir.
    // ==========================================
    std::cout << "###################################" << std::endl;
    std::cout << "# TEST 2: TEMPLATE METHOD         #" << std::endl;
    std::cout << "# Detection (Scenario Step 25)    #" << std::endl;
    std::cout << "# INTERRUPTIBLE — press ENTER     #" << std::endl;
    std::cout << "###################################" << std::endl;

    DetectionSequence detection(TEST_ALARM_SEC, TEST_FLASH_CNT);
    detection.execute(devices);

    // ==========================================
    // TEST 3: SECURITY SEQUENCE (Senaryo Adim 26)
    // Template Method + Chain of Responsibility
    // KESILEMEZ
    //
    // Alarm -> Isiklar -> Polis
    // ==========================================
    std::cout << "###################################" << std::endl;
    std::cout << "# TEST 3: TEMPLATE + CHAIN OF     #" << std::endl;
    std::cout << "#         RESPONSIBILITY           #" << std::endl;
    std::cout << "# Security (Scenario Step 26)     #" << std::endl;
    std::cout << "# NOT interruptible               #" << std::endl;
    std::cout << "###################################" << std::endl;

    SecuritySequence security(TEST_SEC_ALARM, TEST_SEC_LIGHT);
    security.execute(devices);

    // ==========================================
    // CLEANUP
    // ==========================================
    for (size_t i = 0; i < devices.size(); ++i) {
        delete devices[i];
    }
    // Alarm singleton serbest birakma gerekmiyor (program sonlanacak)

    std::cout << "=== ALL TESTS COMPLETED ===" << std::endl;
    return 0;
}
