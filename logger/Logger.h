// ============================================================
// Logger.h - Islem kaydi (REQ4)
// Dosya program acilinca olusur, kapaninca kapanir.
// ============================================================
#ifndef LOGGER_H
#define LOGGER_H

#include <ctime>
#include <fstream>
#include <string>

class Logger {
private:
    std::ofstream file;
    Logger(const Logger&);
    Logger& operator=(const Logger&);

public:
    Logger(const char* path) : file(path) { write("System started"); }

    void write(const std::string& text) {
        char stamp[32];
        std::time_t now = std::time(0);
        std::strftime(stamp, sizeof(stamp), "%Y-%m-%d %H:%M:%S", std::localtime(&now));
        file << "[" << stamp << "] " << text << std::endl;
    }

    void close() {
        write("System shut down");
        file.close();
    }
};

#endif
