// ============================================================
// main.cpp — MSH Smart Home — Full Integration
// Kisi 5: Parsa (Menu, Logging, Integration)
//
// Tum modulleri birlestiren ana dosya.
// 12 Design Pattern + 27 adimlik senaryo
//
// Derleme:
//   g++ -std=c++98 -o msh main.cpp
//   ./msh
// ============================================================

#include "devices/Device.h"
#include "devices/Devices.h"
#include "devices/Factories.h"
#include "mode_state/ModeState.h"
#include "observer_detection/Observer.h"
#include "observer_detection/EmergencySequence.h"

#include <iostream>
#include <vector>
#include <string>
#include <cstdlib>
#include <sstream>

// ============================================================
// COMMAND PATTERN (12. Design Pattern)
// Her menu islemini Command nesnesi olarak sarmalar.
// Boylece logging ve undo/redo otomatik olur.
// ============================================================

class ICommand {
public:
    virtual ~ICommand() {}
    virtual void execute() = 0;
    virtual void undo() = 0;
    virtual std::string getDescription() const = 0;
};

// ---- Command: Cihaz Ac ----
class TurnOnCommand : public ICommand {
private:
    Device* device;
public:
    TurnOnCommand(Device* d) : device(d) {}

    void execute() {
        device->turnOn();
        std::cout << "[CMD] " << device->getName() << " turned ON." << std::endl;
    }

    void undo() {
        device->turnOff();
        std::cout << "[CMD-UNDO] " << device->getName() << " turned OFF." << std::endl;
    }

    std::string getDescription() const {
        return "Turn ON " + device->getName();
    }
};

// ---- Command: Cihaz Kapat ----
class TurnOffCommand : public ICommand {
private:
    Device* device;
    bool wasOn;
public:
    TurnOffCommand(Device* d) : device(d), wasOn(false) {}

    void execute() {
        wasOn = (device->getPowerState() == POWER_ON);
        bool result = device->turnOff();
        if (result) {
            std::cout << "[CMD] " << device->getName() << " turned OFF." << std::endl;
        } else {
            std::cout << "[CMD] " << device->getName() << " cannot be turned off!" << std::endl;
        }
    }

    void undo() {
        if (wasOn) {
            device->turnOn();
            std::cout << "[CMD-UNDO] " << device->getName() << " turned ON." << std::endl;
        }
    }

    std::string getDescription() const {
        return "Turn OFF " + device->getName();
    }
};

// ---- Command: Mod Degistir ----
class ChangeModeCommand : public ICommand {
private:
    ModeContext* ctx;
    IModeStrategy* newMode;
    IModeStrategy* prevMode;
public:
    ChangeModeCommand(ModeContext* c, IModeStrategy* newM, IModeStrategy* prevM)
        : ctx(c), newMode(newM), prevMode(prevM) {}

    void execute() {
        ctx->setMode(newMode);
        std::cout << "[CMD] Mode changed to " << newMode->getName() << std::endl;
    }

    void undo() {
        ctx->setMode(prevMode);
        std::cout << "[CMD-UNDO] Mode reverted to " << prevMode->getName() << std::endl;
    }

    std::string getDescription() const {
        return "Change mode to " + newMode->getName();
    }
};

// ============================================================
// COMMAND HISTORY — Logging + Undo/Redo (Memento-like)
// ============================================================

class CommandHistory {
private:
    std::vector<ICommand*> history;
    int current;

public:
    CommandHistory() : current(-1) {}

    ~CommandHistory() {
        for (size_t i = 0; i < history.size(); ++i) {
            delete history[i];
        }
    }

    void executeCommand(ICommand* cmd) {
        cmd->execute();

        // Redo gecmisini temizle
        while ((int)history.size() > current + 1) {
            delete history.back();
            history.pop_back();
        }

        history.push_back(cmd);
        current++;
        std::cout << "[LOG] " << cmd->getDescription() << std::endl;
    }

    void undoCommand() {
        if (current < 0) {
            std::cout << "[LOG] Nothing to undo." << std::endl;
            return;
        }
        std::cout << "[LOG-UNDO] Undoing: " << history[current]->getDescription() << std::endl;
        history[current]->undo();
        current--;
    }

    void redoCommand() {
        if (current + 1 >= (int)history.size()) {
            std::cout << "[LOG] Nothing to redo." << std::endl;
            return;
        }
        current++;
        std::cout << "[LOG-REDO] Redoing: " << history[current]->getDescription() << std::endl;
        history[current]->execute();
    }

    void printHistory() const {
        std::cout << std::endl;
        std::cout << "=== Command History ===" << std::endl;
        if (current < 0) {
            std::cout << "  (empty)" << std::endl;
        }
        for (int i = 0; i <= current; ++i) {
            std::cout << "  " << (i + 1) << ". " << history[i]->getDescription();
            if (i == current) std::cout << "  <-- current";
            std::cout << std::endl;
        }
        std::cout << "=======================" << std::endl;
    }
};

// ============================================================
// YARDIMCI FONKSIYONLAR
// ============================================================

void listDevices(const std::vector<Device*>& devices) {
    std::cout << std::endl;
    std::cout << "=== Registered Devices ===" << std::endl;
    for (size_t i = 0; i < devices.size(); ++i) {
        std::cout << "[" << i << "] ";
        devices[i]->printInfo();
    }
    std::cout << "==========================" << std::endl;
}

int getDeviceIndex(int deviceCount) {
    std::cout << "Enter device index: ";
    std::string input;
    std::getline(std::cin, input);
    int idx = std::atoi(input.c_str());
    if (idx < 0 || idx >= deviceCount) {
        std::cout << "Invalid index!" << std::endl;
        return -1;
    }
    return idx;
}

std::string intToStr(int n) {
    std::ostringstream oss;
    oss << n;
    return oss.str();
}

void pressEnterToContinue() {
    std::cout << std::endl << "Press ENTER to continue...";
    std::string dummy;
    std::getline(std::cin, dummy);
}

// ============================================================
// SENARYO DEMO — 27 Adim
// ============================================================

void runScenarioDemo(std::vector<Device*>& devices,
                     ModeContext& modeCtx,
                     NormalMode& normalMode, EveningMode& eveningMode,
                     PartyMode& partyMode, CinemaMode& cinemaMode,
                     SystemStateManager& stateMgr,
                     NotificationManager& notifMgr,
                     CommandHistory& cmdHistory) {

    std::cout << std::endl;
    std::cout << "========================================" << std::endl;
    std::cout << "   MSH FULL SCENARIO DEMO (27 Steps)   " << std::endl;
    std::cout << "========================================" << std::endl;
    std::cout << std::endl;

    // ---- Adim 1-3: 3 Light olustur ----
    std::cout << "--- Step 1: Create Light 1 ---" << std::endl;
    Light* light1 = new Light("Light 1", "White", 80);
    devices.push_back(light1);
    light1->printInfo();

    std::cout << "--- Step 2: Create Light 2 ---" << std::endl;
    Light* light2 = new Light("Light 2", "White", 80);
    devices.push_back(light2);
    light2->printInfo();

    std::cout << "--- Step 3: Create Light 3 ---" << std::endl;
    Light* light3 = new Light("Light 3", "Yellow", 60);
    devices.push_back(light3);
    light3->printInfo();

    // ---- Adim 4: Camera olustur ----
    std::cout << "\n--- Step 4: Create Camera ---" << std::endl;
    Camera* cam1 = new Camera("Hikvision Cam", true, 24, true);
    devices.push_back(cam1);
    cam1->printInfo();

    // ---- Adim 5: Samsung TV (Factory Method) ----
    std::cout << "\n--- Step 5: Create Samsung TV (Factory Method) ---" << std::endl;
    TV* tv1 = TVFactory::createTV("Samsung");
    devices.push_back(tv1);
    tv1->printInfo();

    // ---- Adim 6: LG TV (Factory Method) ----
    std::cout << "\n--- Step 6: Create LG TV (Factory Method) ---" << std::endl;
    TV* tv2 = TVFactory::createTV("LG");
    devices.push_back(tv2);
    tv2->printInfo();

    // ---- Adim 7: Detector Pair (Abstract Factory) ----
    std::cout << "\n--- Step 7: Create Detector Pair (Abstract Factory) ---" << std::endl;
    StandardDetectorFactory detFactory;
    std::pair<SmokeDetector*, GasDetector*> detPair = detFactory.createDetectorPair("Kitchen");
    devices.push_back(detPair.first);
    devices.push_back(detPair.second);
    detPair.first->printInfo();
    detPair.second->printInfo();

    // ---- Adim 8: Clone Light 1 (Prototype) ----
    std::cout << "\n--- Step 8: Clone Light 1 (Prototype Pattern) ---" << std::endl;
    Device* light4 = light1->clone();
    devices.push_back(light4);
    std::cout << "Cloned: " << light4->getName() << " (ID: " << light4->getId() << ")" << std::endl;
    light4->printInfo();

    // ---- Adim 9: ChinaLight + Adapter ----
    std::cout << "\n--- Step 9: Create ChinaLight + Adapter (Adapter Pattern) ---" << std::endl;
    ChinaLight* chinaRaw = new ChinaLight("Xiaomi Bulb");
    ChinaLightAdapter* chinaAdapter = new ChinaLightAdapter(chinaRaw);
    devices.push_back(chinaAdapter);
    chinaAdapter->printInfo();

    // ---- Adim 10: Alarm Singleton ----
    std::cout << "\n--- Step 10: Get Alarm (Singleton Pattern) ---" << std::endl;
    Alarm* alarm = Alarm::getInstance();
    devices.push_back(alarm);
    alarm->printInfo();
    std::cout << "Same instance? " << (Alarm::getInstance() == alarm ? "YES" : "NO") << std::endl;

    // ---- Adim 11: MusicSystem ----
    std::cout << "\n--- Step 11: Create MusicSystem ---" << std::endl;
    MusicSystem* music = new MusicSystem("JBL Speaker");
    devices.push_back(music);
    music->printInfo();

    // ---- Adim 12: Tum cihazlari listele ----
    std::cout << "\n--- Step 12: List All Devices ---" << std::endl;
    listDevices(devices);

    pressEnterToContinue();

    // ---- Adim 13: Normal Mode (Strategy) ----
    std::cout << "\n--- Step 13: Set Normal Mode (Strategy Pattern) ---" << std::endl;
    modeCtx.setMode(&normalMode);

    // ---- Adim 14: Evening Mode ----
    std::cout << "\n--- Step 14: Set Evening Mode ---" << std::endl;
    modeCtx.setMode(&eveningMode);

    // ---- Adim 15: Party Mode ----
    std::cout << "\n--- Step 15: Set Party Mode ---" << std::endl;
    modeCtx.setMode(&partyMode);

    // ---- Adim 16: High Performance State ----
    std::cout << "\n--- Step 16: Change to High Performance State (State Pattern) ---" << std::endl;
    stateMgr.changeState("High Performance");

    // ---- Adim 17: Low Power State ----
    std::cout << "\n--- Step 17: Change to Low Power State ---" << std::endl;
    stateMgr.changeState("Low Power");

    // ---- Adim 18: Undo -> High Performance (Memento) ----
    std::cout << "\n--- Step 18: Undo State (Memento Pattern) ---" << std::endl;
    stateMgr.undo();
    std::cout << "Current state: " << stateMgr.getCurrentStateName() << std::endl;

    // ---- Adim 19: Redo -> Low Power (Memento) ----
    std::cout << "\n--- Step 19: Redo State (Memento Pattern) ---" << std::endl;
    stateMgr.redo();
    std::cout << "Current state: " << stateMgr.getCurrentStateName() << std::endl;

    pressEnterToContinue();

    // ---- Adim 20: Light 1 ac (Command) ----
    std::cout << "\n--- Step 20: Turn ON Light 1 (Command Pattern) ---" << std::endl;
    cmdHistory.executeCommand(new TurnOnCommand(light1));

    // ---- Adim 21: Light 2 ac ----
    std::cout << "\n--- Step 21: Turn ON Light 2 (Command Pattern) ---" << std::endl;
    cmdHistory.executeCommand(new TurnOnCommand(light2));

    // ---- Adim 22: Camera kapat ----
    std::cout << "\n--- Step 22: Turn OFF Camera (Command Pattern) ---" << std::endl;
    cmdHistory.executeCommand(new TurnOffCommand(cam1));

    // ---- Adim 23: Undo -> Camera tekrar ac (Command Undo) ----
    std::cout << "\n--- Step 23: Undo Last Command (Camera back ON) ---" << std::endl;
    cmdHistory.undoCommand();

    // ---- Adim 24: Command History goster ----
    std::cout << "\n--- Step 24: Show Command History ---" << std::endl;
    cmdHistory.printHistory();

    pressEnterToContinue();

    // ---- Adim 25: Detection Sequence (Template Method — KESILEBILIR) ----
    std::cout << "\n--- Step 25: Detection Sequence (Template Method) ---" << std::endl;
    std::cout << "   Interruptible: Press any key to acknowledge alarm." << std::endl;
    std::cout << "   (Using short durations for demo: 3s alarm, 2 flashes)" << std::endl;
    DetectionSequence detection(3, 2);  // demo: 3sn alarm, 2 flash
    detection.execute(devices);

    pressEnterToContinue();

    // ---- Adim 26: Security Sequence (Template + Chain — KESILEMEZ) ----
    std::cout << "\n--- Step 26: Security Sequence (Chain of Responsibility) ---" << std::endl;
    std::cout << "   NOT interruptible. Chain: Alarm -> Lights -> Police" << std::endl;
    std::cout << "   (Using short durations for demo: 2s alarm, 2s lights)" << std::endl;
    SecuritySequence security(2, 2);  // demo: 2sn alarm, 2sn isik
    security.execute(devices);

    pressEnterToContinue();

    // ---- Adim 27: Observer — Light 2 ariza, SMS bildirimi ----
    std::cout << "\n--- Step 27: Observer Pattern — Device Failure + SMS ---" << std::endl;
    notifMgr.setupDevice(light2, NOTIFY_SMS);
    std::cout << "Light 2 BEFORE failure:" << std::endl;
    light2->printInfo();
    std::cout << std::endl;
    std::cout << ">> Triggering Light 2 failure..." << std::endl;
    light2->triggerFailure();
    std::cout << std::endl;
    std::cout << "Light 2 AFTER failure:" << std::endl;
    light2->printInfo();

    std::cout << std::endl;
    std::cout << "========================================" << std::endl;
    std::cout << "   ALL 27 STEPS COMPLETED!" << std::endl;
    std::cout << "========================================" << std::endl;
}

// ============================================================
// MAIN — Ana Menu Dongusu
// ============================================================

int main() {
    std::cout << "========================================" << std::endl;
    std::cout << "   My Sweet Home (MSH) Smart Home" << std::endl;
    std::cout << "   CENG 464 — Design Patterns Project" << std::endl;
    std::cout << "========================================" << std::endl;
    std::cout << std::endl;

    // ---- Baslangic cihazlari ----
    std::vector<Device*> devices;

    // Mode & State nesneleri
    NormalMode  normalMode;
    EveningMode eveningMode;
    PartyMode   partyMode;
    CinemaMode  cinemaMode;
    ModeContext modeCtx(&normalMode);
    SystemStateManager stateMgr;

    // Observer / Notification
    NotificationManager notifMgr;

    // Command History (Logging)
    CommandHistory cmdHistory;

    // Detector factory
    StandardDetectorFactory detFactory;

    // ---- ANA MENU ----
    bool running = true;
    while (running) {
        std::cout << std::endl;
        std::cout << "========================================" << std::endl;
        std::cout << "           MSH MAIN MENU" << std::endl;
        std::cout << "========================================" << std::endl;
        std::cout << " 1. List all devices" << std::endl;
        std::cout << " 2. Turn ON a device" << std::endl;
        std::cout << " 3. Turn OFF a device" << std::endl;
        std::cout << " 4. Clone a device (Prototype)" << std::endl;
        std::cout << " 5. Create TV (Factory Method)" << std::endl;
        std::cout << " 6. Create Detector Pair (Abstract Factory)" << std::endl;
        std::cout << " 7. Set notification type" << std::endl;
        std::cout << " 8. Trigger device failure (Observer)" << std::endl;
        std::cout << " 9. Change Mode (Strategy)" << std::endl;
        std::cout << "10. Change System State (State)" << std::endl;
        std::cout << "11. Undo state (Memento)" << std::endl;
        std::cout << "12. Redo state (Memento)" << std::endl;
        std::cout << "13. Run Detection Sequence (Template Method)" << std::endl;
        std::cout << "14. Run Security Sequence (Chain of Resp.)" << std::endl;
        std::cout << "15. Undo last command (Command)" << std::endl;
        std::cout << "16. Redo last command (Command)" << std::endl;
        std::cout << "17. Show command history" << std::endl;
        std::cout << "18. Create Light" << std::endl;
        std::cout << "19. Create Camera" << std::endl;
        std::cout << "20. Create ChinaLight + Adapter" << std::endl;
        std::cout << "21. Create MusicSystem" << std::endl;
        std::cout << "22. Get Alarm (Singleton)" << std::endl;
        std::cout << "----------------------------------------" << std::endl;
        std::cout << "30. Run Full Scenario Demo (27 Steps)" << std::endl;
        std::cout << " 0. Exit" << std::endl;
        std::cout << "========================================" << std::endl;
        std::cout << "Choice: ";

        std::string choiceStr;
        std::getline(std::cin, choiceStr);
        int choice = std::atoi(choiceStr.c_str());

        switch (choice) {

        case 0:
            running = false;
            break;

        case 1:
            listDevices(devices);
            break;

        case 2: {
            listDevices(devices);
            int idx = getDeviceIndex(devices.size());
            if (idx >= 0) {
                cmdHistory.executeCommand(new TurnOnCommand(devices[idx]));
            }
            break;
        }

        case 3: {
            listDevices(devices);
            int idx = getDeviceIndex(devices.size());
            if (idx >= 0) {
                cmdHistory.executeCommand(new TurnOffCommand(devices[idx]));
            }
            break;
        }

        case 4: {
            listDevices(devices);
            int idx = getDeviceIndex(devices.size());
            if (idx >= 0) {
                Device* cloned = devices[idx]->clone();
                if (cloned != 0) {
                    devices.push_back(cloned);
                    std::cout << "Cloned: " << cloned->getName()
                              << " (ID: " << cloned->getId() << ")" << std::endl;
                }
            }
            break;
        }

        case 5: {
            std::cout << "Enter brand (Samsung / LG): ";
            std::string brand;
            std::getline(std::cin, brand);
            TV* tv = TVFactory::createTV(brand);
            if (tv != 0) {
                devices.push_back(tv);
                std::cout << "Created: " << tv->getName()
                          << " (ID: " << tv->getId() << ")" << std::endl;
            } else {
                std::cout << "Unknown brand!" << std::endl;
            }
            break;
        }

        case 6: {
            std::cout << "Enter name prefix (e.g. Kitchen): ";
            std::string prefix;
            std::getline(std::cin, prefix);
            std::pair<SmokeDetector*, GasDetector*> p = detFactory.createDetectorPair(prefix);
            devices.push_back(p.first);
            devices.push_back(p.second);
            std::cout << "Created: " << p.first->getName()
                      << " & " << p.second->getName() << std::endl;
            break;
        }

        case 7: {
            listDevices(devices);
            int idx = getDeviceIndex(devices.size());
            if (idx >= 0) {
                std::cout << "Notification type (0=SMS, 1=Alarm, 2=Log): ";
                std::string tStr;
                std::getline(std::cin, tStr);
                int t = std::atoi(tStr.c_str());
                if (t >= 0 && t <= 2) {
                    NotificationType nt = static_cast<NotificationType>(t);
                    notifMgr.setupDevice(devices[idx], nt);
                    std::cout << "Set " << NotificationManager::typeName(nt)
                              << " notification for " << devices[idx]->getName() << std::endl;
                }
            }
            break;
        }

        case 8: {
            listDevices(devices);
            int idx = getDeviceIndex(devices.size());
            if (idx >= 0) {
                std::cout << "Triggering failure on " << devices[idx]->getName() << "..." << std::endl;
                devices[idx]->triggerFailure();
            }
            break;
        }

        case 9: {
            std::cout << "Select mode:" << std::endl;
            std::cout << "  1. Normal" << std::endl;
            std::cout << "  2. Evening" << std::endl;
            std::cout << "  3. Party" << std::endl;
            std::cout << "  4. Cinema" << std::endl;
            std::cout << "Choice: ";
            std::string mStr;
            std::getline(std::cin, mStr);
            int m = std::atoi(mStr.c_str());
            if (m >= 1 && m <= 4) {
                IModeStrategy* modes[] = { &normalMode, &eveningMode, &partyMode, &cinemaMode };
                modeCtx.setMode(modes[m - 1]);
                std::cout << "Mode set to: " << modeCtx.getModeName() << std::endl;
            } else {
                std::cout << "Invalid choice!" << std::endl;
            }
            break;
        }

        case 10: {
            std::cout << "Select state:" << std::endl;
            std::cout << "  1. Normal" << std::endl;
            std::cout << "  2. High Performance" << std::endl;
            std::cout << "  3. Low Power" << std::endl;
            std::cout << "  4. Sleep" << std::endl;
            std::cout << "Choice: ";
            std::string sStr;
            std::getline(std::cin, sStr);
            int s = std::atoi(sStr.c_str());
            if (s >= 1 && s <= 4) {
                std::string names[] = { "Normal", "High Performance", "Low Power", "Sleep" };
                stateMgr.changeState(names[s - 1]);
            } else {
                std::cout << "Invalid choice!" << std::endl;
            }
            break;
        }

        case 11:
            stateMgr.undo();
            break;

        case 12:
            stateMgr.redo();
            break;

        case 13: {
            std::cout << "Alarm duration in seconds (default 10): ";
            std::string asStr;
            std::getline(std::cin, asStr);
            int as = asStr.empty() ? 10 : std::atoi(asStr.c_str());
            std::cout << "Flash count (default 5): ";
            std::string fcStr;
            std::getline(std::cin, fcStr);
            int fc = fcStr.empty() ? 5 : std::atoi(fcStr.c_str());
            DetectionSequence det(as, fc);
            det.execute(devices);
            break;
        }

        case 14: {
            std::cout << "Alarm duration in seconds (default 5): ";
            std::string saStr;
            std::getline(std::cin, saStr);
            int sa = saStr.empty() ? 5 : std::atoi(saStr.c_str());
            std::cout << "Light duration in seconds (default 5): ";
            std::string lsStr;
            std::getline(std::cin, lsStr);
            int ls = lsStr.empty() ? 5 : std::atoi(lsStr.c_str());
            SecuritySequence sec(sa, ls);
            sec.execute(devices);
            break;
        }

        case 15:
            cmdHistory.undoCommand();
            break;

        case 16:
            cmdHistory.redoCommand();
            break;

        case 17:
            cmdHistory.printHistory();
            break;

        case 18: {
            std::cout << "Light name: ";
            std::string lname;
            std::getline(std::cin, lname);
            std::cout << "Color (White/Yellow/Red...): ";
            std::string lcolor;
            std::getline(std::cin, lcolor);
            std::cout << "Illumination (0-100): ";
            std::string lilStr;
            std::getline(std::cin, lilStr);
            int lil = std::atoi(lilStr.c_str());
            Light* nl = new Light(lname, lcolor, lil);
            devices.push_back(nl);
            std::cout << "Created: ";
            nl->printInfo();
            break;
        }

        case 19: {
            std::cout << "Camera name: ";
            std::string cname;
            std::getline(std::cin, cname);
            Camera* nc = new Camera(cname);
            devices.push_back(nc);
            std::cout << "Created: ";
            nc->printInfo();
            break;
        }

        case 20: {
            std::cout << "China light model name: ";
            std::string clname;
            std::getline(std::cin, clname);
            ChinaLight* cl = new ChinaLight(clname);
            ChinaLightAdapter* cla = new ChinaLightAdapter(cl);
            devices.push_back(cla);
            std::cout << "Created with adapter: ";
            cla->printInfo();
            break;
        }

        case 21: {
            std::cout << "MusicSystem name: ";
            std::string msname;
            std::getline(std::cin, msname);
            MusicSystem* ms = new MusicSystem(msname);
            devices.push_back(ms);
            std::cout << "Created: ";
            ms->printInfo();
            break;
        }

        case 22: {
            Alarm* a = Alarm::getInstance();
            // Listeye ekle (eger yoksa)
            bool found = false;
            for (size_t i = 0; i < devices.size(); ++i) {
                if (devices[i] == a) { found = true; break; }
            }
            if (!found) devices.push_back(a);
            std::cout << "Alarm Singleton:" << std::endl;
            a->printInfo();
            break;
        }

        case 30: {
            // Mevcut cihazlari temizle (demo icin bos baslasin)
            for (size_t i = 0; i < devices.size(); ++i) {
                if (devices[i]->getType() != "Alarm (Singleton)") {
                    delete devices[i];
                }
            }
            devices.clear();

            runScenarioDemo(devices, modeCtx,
                           normalMode, eveningMode, partyMode, cinemaMode,
                           stateMgr, notifMgr, cmdHistory);
            break;
        }

        default:
            std::cout << "Invalid choice! Try again." << std::endl;
        }
    }

    // ---- CLEANUP ----
    for (size_t i = 0; i < devices.size(); ++i) {
        if (devices[i]->getType() != "Alarm (Singleton)") {
            delete devices[i];
        }
    }

    std::cout << std::endl;
    std::cout << "MSH Smart Home shut down. Goodbye!" << std::endl;
    return 0;
}
