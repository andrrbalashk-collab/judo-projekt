#pragma once
#include <chrono>
#include <ctime>
#include <fstream>
#include <iomanip>
#include <string>
#include "ILogger.h"

class FileLogger : public ILogger {
public:
    FileLogger(const std::string& fileName = "judo_log.txt")
        : fileName(fileName) {
    }

    void info(const std::string& message) override {
        write("INFO", message);
    }

    void warning(const std::string& message) override {
        write("WARNING", message);
    }

    void error(const std::string& message) override {
        write("ERROR", message);
    }

private:
    std::string fileName;

    void write(const std::string& level, const std::string& message) {
        std::time_t now = std::chrono::system_clock::to_time_t(std::chrono::system_clock::now());
        std::tm localTime{};
        localtime_s(&localTime, &now);

        std::ofstream file(fileName, std::ios::app);
        file << std::put_time(&localTime, "%Y-%m-%d %H:%M:%S")
             << " [" << level << "] " << message << std::endl;
    }
};
