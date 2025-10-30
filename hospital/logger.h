#ifndef HOSPITAL_LOGGER_H
#define HOSPITAL_LOGGER_H

#include <fstream>
#include <string>

class Logger {
private:
    std::ofstream file;

public:
    Logger(const std::string& filename);

    ~Logger();

    void log(const std::string& message);
};


#endif //HOSPITAL_LOGGER_H
