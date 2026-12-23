// ============================================================
// Observer.h — OBSERVER PATTERN (REQ9)
// Kisi 3: Emre
//
// Cihaz arizalandiginda kullaniciya bildirim gonder.
// Bildirim turu: SMS, Alarm veya Log
// Ahmad'in Device.h'deki IDeviceObserver arayuzunu uygular.
// ============================================================

#ifndef OBSERVER_H
#define OBSERVER_H

#include "../devices/Device.h"
#include <iostream>
#include <fstream>
#include <string>

// ---- Concrete Observer: SMS Bildirimi ----
class SMSNotifier : public IDeviceObserver {
public:
    void onDeviceFailure(const std::string& deviceName, int deviceId) {
        std::cout << "A SMS is sent (" << deviceName << " failure)." << std::endl;
    }
};

// ---- Concrete Observer: Alarm Bildirimi ----
class AlarmNotifier : public IDeviceObserver {
public:
    void onDeviceFailure(const std::string& deviceName, int deviceId) {
        std::cout << "[ALARM NOTIFICATION] Device failure: "
                  << deviceName << " (ID: " << deviceId << ")" << std::endl;
    }
};

// ---- Concrete Observer: Log Dosyasina Yazma ----
class LogNotifier : public IDeviceObserver {
public:
    void onDeviceFailure(const std::string& deviceName, int deviceId) {
        std::cout << "[LOG] Device failure recorded: "
                  << deviceName << " (ID: " << deviceId << ")" << std::endl;

        std::ofstream logFile("msh_failures.log", std::ios::app);
        if (logFile.is_open()) {
            logFile << "FAILURE: " << deviceName
                    << " (ID: " << deviceId << ")" << std::endl;
            logFile.close();
        }
    }
};

// ---- Bildirim Turu Enum ----
enum NotificationType { NOTIFY_SMS, NOTIFY_ALARM, NOTIFY_LOG };

// ---- Notification Manager ----
// Kullanicinin sectigi bildirim turunu cihaza baglar.

class NotificationManager {
private:
    SMSNotifier   smsNotifier;
    AlarmNotifier alarmNotifier;
    LogNotifier   logNotifier;

public:
    IDeviceObserver* getNotifier(NotificationType type) {
        switch (type) {
            case NOTIFY_SMS:   return &smsNotifier;
            case NOTIFY_ALARM: return &alarmNotifier;
            case NOTIFY_LOG:   return &logNotifier;
            default:           return &smsNotifier;
        }
    }

    void setupDevice(Device* device, NotificationType type) {
        device->attachObserver(getNotifier(type));
    }

    static std::string typeName(NotificationType type) {
        switch (type) {
            case NOTIFY_SMS:   return "SMS";
            case NOTIFY_ALARM: return "Alarm";
            case NOTIFY_LOG:   return "Log";
            default:           return "Unknown";
        }
    }
};

#endif
