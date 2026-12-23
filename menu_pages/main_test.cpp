#include "Pages.h"
#include "HomeStatus.h"
#include "../mode_state/ModeState.h"
int main() {
    std::vector<Device*> devices;
    devices.push_back(new Light("Chandelier", "White", 80));
    devices.push_back(new Camera("Camera 1", true, 24, true));
    devices.push_back(new SamsungTV());
    devices.push_back(new MusicSystem());
    devices[0]->turnOn();
    NormalMode normal; ModeContext mode(&normal); SystemStateManager state;
    showHomeStatus(mode.getModeName(), state.getCurrentStateName(), devices);
    showManual(); showAbout(); showShutdown();
    for (size_t i = 0; i < devices.size(); ++i) delete devices[i];
}
