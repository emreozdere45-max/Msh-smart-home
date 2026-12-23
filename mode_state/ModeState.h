#ifndef MODE_STATE_H
#define MODE_STATE_H

#include <iostream>
#include <string>
#include <stack>

// STRATEGY PATTERN

class IModeStrategy {
public:
virtual ~IModeStrategy() {}
virtual std::string getName() const = 0;
virtual void apply() const = 0;
// Modun istedigi cihaz durumlari (kamera ve dedektorler hep acik)
virtual bool lightOn() const = 0;
virtual bool tvOn() const = 0;
virtual bool musicOn() const = 0;
};

class NormalMode : public IModeStrategy {
public:
std::string getName() const { return "Normal"; }
bool lightOn() const { return true; }
bool tvOn() const { return false; }
bool musicOn() const { return false; }
void apply() const {
std::cout << "[Mode: Normal] Lights ON, TV OFF, Music OFF, Camera/Detectors ON\n";
}
};

class EveningMode : public IModeStrategy {
public:
std::string getName() const { return "Evening"; }
bool lightOn() const { return false; }
bool tvOn() const { return false; }
bool musicOn() const { return false; }
void apply() const {
std::cout << "[Mode: Evening] Lights OFF, TV OFF, Music OFF, Camera/Detectors ON\n";
}
};

class PartyMode : public IModeStrategy {
public:
std::string getName() const { return "Party"; }
bool lightOn() const { return true; }
bool tvOn() const { return false; }
bool musicOn() const { return true; }
void apply() const {
std::cout << "[Mode: Party] Lights ON, Music ON, TV OFF, Camera/Detectors ON\n";
}
};

class CinemaMode : public IModeStrategy {
public:
std::string getName() const { return "Cinema"; }
bool lightOn() const { return false; }
bool tvOn() const { return true; }
bool musicOn() const { return false; }
void apply() const {
std::cout << "[Mode: Cinema] Lights OFF, TV ON, Music OFF, Camera/Detectors ON\n";
}
};

class ModeContext {
private:
IModeStrategy* currentMode;
public:
ModeContext(IModeStrategy* initial) : currentMode(initial) {}

void setMode(IModeStrategy* mode) {
    currentMode = mode;
    if (currentMode) currentMode->apply();
}

IModeStrategy* getMode() const { return currentMode; }

std::string getModeName() const {
    return currentMode ? currentMode->getName() : "None";
}
};

// STATE PATTERN

class ISystemState {
public:
virtual ~ISystemState() {}
virtual std::string getName() const = 0;
virtual void handle() const = 0;
};

class NormalState : public ISystemState {
public:
std::string getName() const { return "Normal"; }
void handle() const {
std::cout << "[State: Normal] Balanced power and performance.\n";
}
};

class HighPerformanceState : public ISystemState {
public:
std::string getName() const { return "High Performance"; }
void handle() const {
std::cout << "[State: High Performance] Maximum speed and full brightness.\n";
}
};

class LowPowerState : public ISystemState {
public:
std::string getName() const { return "Low Power"; }
void handle() const {
std::cout << "[State: Low Power] Energy saving mode active.\n";
}
};

class SleepState : public ISystemState {
public:
std::string getName() const { return "Sleep"; }
void handle() const {
std::cout << "[State: Sleep] Minimal system activity.\n";
}
};

// MEMENTO PATTERN

class StateMemento {
private:
std::string stateName;
public:
StateMemento(const std::string& name) : stateName(name) {}
std::string getStateName() const { return stateName; }
};

class SystemStateManager {
private:
ISystemState* currentState;
NormalState normalState;
HighPerformanceState highPerfState;
LowPowerState lowPowerState;
SleepState sleepState;

std::stack<StateMemento> undoStack;
std::stack<StateMemento> redoStack;

ISystemState* getStateByName(const std::string& name) {
    if (name == "High Performance") return &highPerfState;
    if (name == "Low Power") return &lowPowerState;
    if (name == "Sleep") return &sleepState;
    return &normalState;
}
public:
SystemStateManager() : currentState(&normalState) {}

std::string getCurrentStateName() const {
    return currentState->getName();
}

void changeState(const std::string& newStateName) {
    undoStack.push(StateMemento(currentState->getName()));
    while (!redoStack.empty()) redoStack.pop();
    currentState = getStateByName(newStateName);
    currentState->handle();
}

void undo() {
    if (undoStack.empty()) {
        std::cout << "[Memento] No previous state.\n";
        return;
    }

    redoStack.push(StateMemento(currentState->getName()));
    StateMemento prev = undoStack.top();
    undoStack.pop();
    currentState = getStateByName(prev.getStateName());
    std::cout << "[Memento - P] Restored previous state -> ";
    currentState->handle();
}

void redo() {
    if (redoStack.empty()) {
        std::cout << "[Memento] No next state.\n";
        return;
    }

    undoStack.push(StateMemento(currentState->getName()));
    StateMemento next = redoStack.top();
    redoStack.pop();
    currentState = getStateByName(next.getStateName());
    std::cout << "[Memento - N] Restored next state -> ";
    currentState->handle();
}
};

#endif
