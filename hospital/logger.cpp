#include "logger.h"

#include <iostream>

Logger::Logger(const std::string& filename) {
    file.open(filename, std::ios::out);
    if (!file.is_open()) {
        std::cerr << "Error: could not open log file: " << filename << std::endl;
    }
}

Logger::~Logger() {
    if (file.is_open()) {
        file.close();
    }
}

void Logger::log(const std::string& message) {
    if (file.is_open()) {
        file << message << std::endl;
    }
    std::cout << message << std::endl;
}