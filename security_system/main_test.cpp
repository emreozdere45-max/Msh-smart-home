// ============================================================
// main_test.cpp - Kisi 4 (Furkan) test dosyasi
// ============================================================

#include "SecuritySystem.h"

static int failed = 0;

static void check(const std::string& what, bool ok) {
    std::cout << (ok ? "[PASS] " : "[FAIL] ") << what << std::endl;
    if (!ok) ++failed;
}

int main() {
    std::vector<Device*> devices;
    Light* light1 = new Light("Light 1");
    Light* light2 = new Light("Light 2");
    Light* light3 = new Light("Light 3");
    Light* light4 = new Light("Light 4");
    Camera* camera = new Camera("Camera 1", true, 24, true);
    devices.push_back(light1);
    devices.push_back(light2);
    devices.push_back(light3);
    devices.push_back(light4);
    devices.push_back(new ChinaLightAdapter(new ChinaLight("Light 11")));
    devices.push_back(camera);

    SecuritySystem security; // alarm 5 sn, isiklar 5 sn

    std::cout << "\n--- TEST 1: Security kapali ---" << std::endl;
    security.setActive(false);
    check("Sequence did not start", !security.onMotionDetected(camera, devices));
    security.setActive(true);

    std::cout << "\n--- TEST 2: Kamera kapali ---" << std::endl;
    camera->turnOff();
    check("Sequence did not start", !security.onMotionDetected(camera, devices));
    camera->turnOn();

    std::cout << "\n--- TEST 3: Hareket algilandi (Senaryo Adim 26) ---" << std::endl;
    light1->turnOn();          // Light 1 onceden acik
    light2->triggerFailure();  // Light 2 bozuk
    delete light3;             // Light 3 silindi
    devices.erase(devices.begin() + 2);

    check("Sequence completed", security.onMotionDetected(camera, devices));
    check("Light 1 is still ON", light1->getPowerState() == POWER_ON);
    check("Light 2 (broken) stayed OFF", light2->getPowerState() == POWER_OFF);
    check("Light 4 is OFF again", light4->getPowerState() == POWER_OFF);

    for (size_t i = 0; i < devices.size(); ++i) delete devices[i];

    std::cout << (failed == 0 ? "\n=== ALL TESTS PASSED ===" : "\n=== SOME TESTS FAILED ===") << std::endl;
    return failed;
}
