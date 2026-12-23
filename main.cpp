// ============================================================
// main.cpp - MSH Smart Home - Full Integration
// Kisi 5: Parsa (Menu, Command Pattern, Integration)
//
// Hocanin istedigi 10 secenekli menu + 3 simule olay (Adim 25-27)
//
// Derleme: g++ -std=c++98 -o msh main.cpp
// ============================================================

#include "devices/Devices.h"
#include "devices/Factories.h"
#include "logger/Logger.h"
#include "menu_pages/HomeStatus.h"
#include "menu_pages/Pages.h"
#include "mode_state/ModeState.h"
#include "observer_detection/EmergencySequence.h"
#include "observer_detection/Observer.h"
#include "security_system/SecuritySystem.h"

#include <cctype>
#include <cstdlib>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <vector>

typedef std::vector<Device*> DeviceList;

// ============================================================
// COMMAND PATTERN
// ============================================================

class ICommand {
public:
    virtual ~ICommand() {}
    virtual void execute() = 0;
    virtual void undo() = 0;
    virtual std::string getDescription() const = 0;
};

class TurnOnCommand : public ICommand {
private:
    Device* device;
    bool wasOn;
public:
    TurnOnCommand(Device* d) : device(d), wasOn(false) {}

    void execute() {
        wasOn = (device->getPowerState() == POWER_ON);
        device->turnOn();
        std::cout << device->getName() << " on" << std::endl;
    }
    void undo() { if (!wasOn) device->turnOff(); }
    std::string getDescription() const { return "Power on " + device->getName(); }
};

class TurnOffCommand : public ICommand {
private:
    Device* device;
    bool wasOn;
public:
    TurnOffCommand(Device* d) : device(d), wasOn(false) {}

    void execute() {
        wasOn = (device->getPowerState() == POWER_ON);
        // Dedektorler kritik cihazdir, turnOff() false doner
        if (device->turnOff()) std::cout << device->getName() << " off" << std::endl;
    }
    void undo() { if (wasOn) device->turnOn(); }
    std::string getDescription() const { return "Power off " + device->getName(); }
};

// Modun istedigi isik, TV ve muzik durumunu cihazlara uygular
void applyMode(const IModeStrategy* mode, DeviceList& devices) {
    for (size_t i = 0; i < devices.size(); ++i) {
        Device* d = devices[i];
        if (d->getOperationMode() == MODE_INACTIVE) continue; // bozuk
        bool on;
        if (dynamic_cast<Light*>(d) != 0) on = mode->lightOn();
        else if (dynamic_cast<TV*>(d) != 0) on = mode->tvOn();
        else if (dynamic_cast<MusicSystem*>(d) != 0) on = mode->musicOn();
        else continue; // kamera ve dedektorlere dokunma

        if (on != (d->getPowerState() == POWER_ON)) {
            if (on) d->turnOn(); else d->turnOff();
        }
    }
}

class ChangeModeCommand : public ICommand {
private:
    ModeContext& context;
    DeviceList& devices;
    IModeStrategy* newMode;
    IModeStrategy* oldMode;

    void change(IModeStrategy* mode) {
        context.setMode(mode);
        applyMode(mode, devices);
        std::cout << "Mode changed to " << mode->getName() << std::endl;
    }
public:
    ChangeModeCommand(ModeContext& c, DeviceList& d, IModeStrategy* mode)
        : context(c), devices(d), newMode(mode), oldMode(c.getMode()) {}

    void execute() { change(newMode); }
    void undo() { change(oldMode); }
    std::string getDescription() const { return "Change mode to " + newMode->getName(); }
};

// Komutlari calistirir, log'a yazar, geri alir
class CommandHistory {
private:
    std::vector<ICommand*> history;
    Logger& logger;
    CommandHistory(const CommandHistory&);
    CommandHistory& operator=(const CommandHistory&);
public:
    CommandHistory(Logger& l) : logger(l) {}
    ~CommandHistory() { clear(); }

    void run(ICommand* command) {
        command->execute();
        logger.write(command->getDescription());
        history.push_back(command);
    }

    void undoLast() {
        if (history.empty()) {
            std::cout << "Nothing to undo." << std::endl;
            return;
        }
        ICommand* last = history.back();
        history.pop_back();
        last->undo();
        std::cout << "Undone: " << last->getDescription() << std::endl;
        logger.write("Undo: " + last->getDescription());
        delete last;
    }

    // Cihaz silinince eski komutlar gecersiz isaretci tutmasin
    void clear() {
        for (size_t i = 0; i < history.size(); ++i) delete history[i];
        history.clear();
    }
};

// ============================================================
// YARDIMCILAR
// ============================================================

std::string toText(int n) {
    std::ostringstream out;
    out << n;
    return out.str();
}

// Girdi biterse program sonsuz donguye girmesin
bool readLine(const std::string& question, std::string& answer) {
    std::cout << question;
    if (!std::getline(std::cin, answer)) { answer = ""; return false; }
    if (!answer.empty() && answer[answer.size() - 1] == '\r') answer.erase(answer.size() - 1);
    return true;
}

char askLetter(const std::string& question) {
    std::string text;
    readLine(question, text);
    return text.empty() ? ' ' : static_cast<char>(std::toupper(static_cast<unsigned char>(text[0])));
}

// Bos birakilirsa varsayilan deger
int askNumber(const std::string& question, int defaultValue) {
    std::string text;
    readLine(question, text);
    return text.empty() ? defaultValue : std::atoi(text.c_str());
}

std::string askText(const std::string& question, const std::string& defaultValue) {
    std::string text;
    readLine(question, text);
    return text.empty() ? defaultValue : text;
}

bool isKind(const Device* d, char kind) {
    switch (kind) {
        case 'L': return dynamic_cast<const Light*>(d) != 0;
        case 'C': return dynamic_cast<const Camera*>(d) != 0;
        case 'T': return dynamic_cast<const TV*>(d) != 0;
        case 'D': return dynamic_cast<const SmokeDetector*>(d) != 0 || dynamic_cast<const GasDetector*>(d) != 0;
        case 'S': return dynamic_cast<const MusicSystem*>(d) != 0;
    }
    return false;
}

std::string kindName(char kind) {
    switch (kind) {
        case 'L': return "Light";
        case 'C': return "Camera";
        case 'T': return "TV";
        case 'D': return "Smoke and Gas Detector";
        case 'S': return "Sound System";
    }
    return "";
}

// ============================================================
// UYGULAMA
// ============================================================

class SmartHome {
private:
    Logger logger;
    DeviceList devices;
    std::map<char, int> lastId; // her turun kendi sayaci, silinen ID tekrar kullanilmaz

    NormalMode normalMode;
    EveningMode eveningMode;
    PartyMode partyMode;
    CinemaMode cinemaMode;
    ModeContext modeContext;
    SystemStateManager stateManager;

    NotificationManager notifications;
    SecuritySystem security;
    CommandHistory commands;

    void store(Device* d, int id) {
        d->setId(id);
        devices.push_back(d);
    }

    // Isim: "Light 2" ya da kullanici isim verdiyse "Light 2 Chandelier"
    std::string label(char kind, int id, const std::string& given) const {
        std::string text = kindName(kind) + " " + toText(id);
        return given.empty() ? text : text + " " + given;
    }

    // Belirtilen turu listeler, ID sorar. Bulamazsa 0 doner.
    int chooseId(char kind) {
        bool any = false;
        for (size_t i = 0; i < devices.size(); ++i) {
            if (isKind(devices[i], kind)) { devices[i]->printInfo(); any = true; }
        }
        if (!any) {
            std::cout << "No " << kindName(kind) << " in the system." << std::endl;
            return 0;
        }
        int id = askNumber("Enter id: ", 0);
        if (find(kind, id) == 0) {
            std::cout << "There is no " << kindName(kind) << " " << id << "." << std::endl;
            return 0;
        }
        return id;
    }

    Device* find(char kind, int id) {
        for (size_t i = 0; i < devices.size(); ++i) {
            if (isKind(devices[i], kind) && devices[i]->getId() == id) return devices[i];
        }
        return 0;
    }

    NotificationType askNotification() {
        char c = askLetter("Failure notification - (S)MS, (A)larm, (L)og: ");
        return c == 'A' ? NOTIFY_ALARM : (c == 'L' ? NOTIFY_LOG : NOTIFY_SMS);
    }

    // Tek bir cihazi kullaniciya sorarak olusturur
    Device* configure(char kind, int id, std::string& given) {
        std::cout << "-- " << kindName(kind) << " " << id << " configuration --" << std::endl;
        Device* d = 0;
        if (kind == 'L') {
            char connector = askLetter("Connector - (S)tandard, (C)hina: ");
            given = askText("Name: ", "");
            std::string color = askText("Color [White]: ", "White");
            int illumination = askNumber("Illumination % [80]: ", 80);
            if (connector == 'C') d = new ChinaLightAdapter(new ChinaLight(label(kind, id, given)), color, illumination);
            else d = new Light("", color, illumination);
        } else if (kind == 'C') {
            given = askText("Name: ", "");
            bool motion = askLetter("Motion detection (Y/N) [Y]: ") != 'N';
            int fps = askNumber("FPS [24]: ", 24);
            bool night = askLetter("Night vision (Y/N) [Y]: ") != 'N';
            d = new Camera("", motion, fps, night);
        } else { // TV
            bool lg = askLetter("Model - (S)amsung, (L)G: ") == 'L';
            given = lg ? "LG" : "Samsung";
            d = TVFactory::createTV(given); // Factory Method
        }
        d->setName(label(kind, id, given));
        notifications.setupDevice(d, askNotification());
        return d;
    }

    void addDetectors(int quantity) {
        StandardDetectorFactory factory; // Abstract Factory: ikisi birlikte
        for (int i = 0; i < quantity; ++i) {
            int id = ++lastId['D'];
            std::string given = askText("Detector name [S&G Detector]: ", "S&G Detector");
            std::pair<SmokeDetector*, GasDetector*> pair = factory.createDetectorPair(given + " " + toText(id));
            NotificationType type = askNotification();
            notifications.setupDevice(pair.first, type);
            notifications.setupDevice(pair.second, type);
            store(pair.first, id);
            store(pair.second, id);
        }
    }

    void addDevice() {
        char kind = askLetter("(L)ight, Smoke & Gas (D)etector, (C)amera, (T)V: ");
        if (kind != 'L' && kind != 'D' && kind != 'C' && kind != 'T') {
            std::cout << "Invalid device type." << std::endl;
            return;
        }
        int quantity = askNumber("Quantity [1]: ", 1);
        if (quantity < 1 || quantity > 50) {
            std::cout << "Quantity must be between 1 and 50." << std::endl;
            return;
        }

        int first = lastId[kind] + 1;
        if (kind == 'D') {
            addDetectors(quantity);
        } else {
            std::string given;
            Device* prototype = configure(kind, ++lastId[kind], given);
            store(prototype, lastId[kind]);

            bool copy = quantity > 1 &&
                        askLetter("Copy this configuration to the others? (Y/N): ") == 'Y';
            for (int i = 1; i < quantity; ++i) {
                int id = ++lastId[kind];
                if (copy) {
                    Device* d = prototype->clone(); // Prototype
                    d->setName(label(kind, id, given));
                    store(d, id);
                } else {
                    std::string other;
                    Device* d = configure(kind, id, other);
                    store(d, id);
                }
            }
        }
        applyMode(modeContext.getMode(), devices); // yeni cihaz moda uysun

        std::string text = kindName(kind) + " " + toText(first);
        if (quantity > 1) text += ".." + toText(lastId[kind]);
        std::cout << text << " added." << std::endl;
        logger.write("Add " + text);
    }

    void removeDevice() {
        char kind = askLetter("(L)ight, Smoke & Gas (D)etector, (C)amera, (T)V: ");
        if (kind == 'S' || kindName(kind).empty()) {
            std::cout << "Invalid device type." << std::endl;
            return;
        }
        int id = chooseId(kind);
        if (id == 0) return;

        commands.clear();
        for (size_t i = devices.size(); i > 0; --i) { // dedektor cifti birlikte silinir
            Device* d = devices[i - 1];
            if (isKind(d, kind) && d->getId() == id) {
                devices.erase(devices.begin() + (i - 1));
                delete d;
            }
        }
        std::string text = kindName(kind) + " " + toText(id);
        std::cout << text << " removed." << std::endl;
        logger.write("Remove " + text);
    }

    void powerDevice(bool on) {
        char kind = askLetter("(L)ight, Smoke & Gas (D)etector, (C)amera, (T)V, (S)ound System: ");
        if (kindName(kind).empty()) {
            std::cout << "Invalid device type." << std::endl;
            return;
        }
        int id = chooseId(kind);
        if (id == 0) return;
        for (size_t i = 0; i < devices.size(); ++i) {
            if (!isKind(devices[i], kind) || devices[i]->getId() != id) continue;
            if (on) commands.run(new TurnOnCommand(devices[i]));
            else commands.run(new TurnOffCommand(devices[i]));
        }
    }

    void changeMode() {
        IModeStrategy* mode = 0;
        switch (askLetter("(N)ormal, (E)vening, (P)arty, (C)inema: ")) {
            case 'N': mode = &normalMode; break;
            case 'E': mode = &eveningMode; break;
            case 'P': mode = &partyMode; break;
            case 'C': mode = &cinemaMode; break;
            default: std::cout << "Invalid mode." << std::endl; return;
        }
        commands.run(new ChangeModeCommand(modeContext, devices, mode));
    }

    void changeState() {
        switch (askLetter("(N)ormal, (H)igh Performance, (L)ow Power, (S)leep, (P)revious one, ne(X)t one: ")) {
            case 'N': stateManager.changeState("Normal"); break;
            case 'H': stateManager.changeState("High Performance"); break;
            case 'L': stateManager.changeState("Low Power"); break;
            case 'S': stateManager.changeState("Sleep"); break;
            case 'P': stateManager.undo(); break; // Memento
            case 'X': stateManager.redo(); break;
            default: std::cout << "Invalid state." << std::endl; return;
        }
        std::cout << "State changed to " << stateManager.getCurrentStateName() << std::endl;
        logger.write("State is " + stateManager.getCurrentStateName());
    }

    // ---- Simule olaylar (Senaryo Adim 25-27) ----

    void simulateSmoke() {
        bool any = false;
        for (size_t i = 0; i < devices.size(); ++i) any = any || isKind(devices[i], 'D');
        if (!any) {
            std::cout << "There is no detector in the system." << std::endl;
            return;
        }
        logger.write("Event: smoke detected");
        DetectionSequence detection(10, 5);
        detection.execute(devices);
    }

    void simulateMotion() {
        const Camera* camera = 0;
        for (size_t i = 0; i < devices.size() && camera == 0; ++i) {
            const Camera* c = dynamic_cast<const Camera*>(devices[i]);
            if (c != 0 && c->getPowerState() == POWER_ON && c->getOperationMode() == MODE_ACTIVE) camera = c;
        }
        logger.write("Event: motion detected");
        security.onMotionDetected(camera, devices);
    }

    void simulateFailure() {
        char kind = askLetter("(L)ight, Smoke & Gas (D)etector, (C)amera, (T)V: ");
        if (kindName(kind).empty()) {
            std::cout << "Invalid device type." << std::endl;
            return;
        }
        int id = chooseId(kind);
        if (id == 0) return;
        Device* d = find(kind, id);
        d->triggerFailure(); // Observer
        d->printInfo();
        logger.write("Event: " + d->getName() + " failed");
    }

    void printMenu() const {
        std::cout << std::endl
                  << "MY SWEET HOME (MSH)" << std::endl
                  << "[1] Get Home Status" << std::endl
                  << "[2] Add Device" << std::endl
                  << "[3] Remove Device" << std::endl
                  << "[4] Power on Device" << std::endl
                  << "[5] Power off Device" << std::endl
                  << "[6] Change Mode" << std::endl
                  << "[7] Change State" << std::endl
                  << "[8] Manual" << std::endl
                  << "[9] About" << std::endl
                  << "[10] Shutdown" << std::endl
                  << "Simulated events: [11] Smoke  [12] Motion  [13] Device failure" << std::endl
                  << "Extra: [14] Undo last command" << std::endl;
    }

public:
    SmartHome() : logger("msh_log.txt"), modeContext(&normalMode), commands(logger) {
        MusicSystem* music = new MusicSystem("Sound System 1");
        store(music, ++lastId['S']);
    }

    ~SmartHome() {
        commands.clear();
        for (size_t i = 0; i < devices.size(); ++i) delete devices[i];
    }

    void run() {
        std::string choice;
        while (true) {
            printMenu();
            if (!readLine("Choice: ", choice)) break;
            logger.write("Menu " + choice);

            switch (std::atoi(choice.c_str())) {
                case 1:
                    showHomeStatus(modeContext.getModeName(), stateManager.getCurrentStateName(), devices);
                    break;
                case 2: addDevice(); break;
                case 3: removeDevice(); break;
                case 4: powerDevice(true); break;
                case 5: powerDevice(false); break;
                case 6: changeMode(); break;
                case 7: changeState(); break;
                case 8: showManual(); break;
                case 9: showAbout(); break;
                case 10:
                    showShutdown();
                    logger.close();
                    return;
                case 11: simulateSmoke(); break;
                case 12: simulateMotion(); break;
                case 13: simulateFailure(); break;
                case 14: commands.undoLast(); break;
                default: std::cout << "Invalid choice." << std::endl;
            }
        }
        logger.close();
    }
};

int main() {
    SmartHome home;
    home.run();
    return 0;
}
