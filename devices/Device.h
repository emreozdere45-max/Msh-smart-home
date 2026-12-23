#ifndef DEVICE_H
#define DEVICE_H

#include <iostream>
#include <string>
#include <vector>

enum PowerState { POWER_OFF, POWER_ON };
enum OperationMode { MODE_ACTIVE, MODE_INACTIVE };

// Person 3 (Observer) entegrasyonu icin arayuz
class IDeviceObserver {
public:
    virtual ~IDeviceObserver() {}
    virtual void onDeviceFailure(const std::string& deviceName, int deviceId) = 0;
};

class Device {
protected:
    int id;
    std::string name;
    PowerState powerState;
    OperationMode operationMode;
    std::string data;
    std::vector<IDeviceObserver*> observers;

    static int nextId;

public:
    Device(const std::string& name, PowerState initialPower = POWER_OFF)
        : id(nextId++), name(name), powerState(initialPower),
          operationMode(MODE_ACTIVE), data("OK") {}

    Device(const Device& other)
        : id(nextId++), name(other.name), powerState(other.powerState),
          operationMode(other.operationMode), data(other.data), observers(other.observers) {}

    virtual ~Device() {}

    virtual Device* clone() const = 0;
    virtual std::string getType() const = 0;

    virtual void turnOn() { powerState = POWER_ON; }

    virtual bool turnOff() {
        powerState = POWER_OFF;
        return true;
    }

    virtual void printInfo() const {
        std::cout << "[" << getType() << " | ID: " << id << "] "
                  << name
                  << " | Power: " << (powerState == POWER_ON ? "ON" : "OFF")
                  << " | Mode: " << (operationMode == MODE_ACTIVE ? "ACTIVE" : "INACTIVE")
                  << " | Data: " << data << std::endl;
    }

    void attachObserver(IDeviceObserver* obs) { observers.push_back(obs); }

    void triggerFailure() {
        operationMode = MODE_INACTIVE;
        data = "FAILURE";
        for (size_t i = 0; i < observers.size(); ++i) {
            if (observers[i] != 0) {
                observers[i]->onDeviceFailure(name, id);
            }
        }
    }

    int getId() const { return id; }
    void setId(int newId) { id = newId; } // her cihaz turunun kendi numarasi icin
    std::string getName() const { return name; }
    PowerState getPowerState() const { return powerState; }
    OperationMode getOperationMode() const { return operationMode; }
    std::string getData() const { return data; }
    void setData(const std::string& d) { data = d; }
    void setName(const std::string& n) { name = n; }
};

int Device::nextId = 1;

#endif
