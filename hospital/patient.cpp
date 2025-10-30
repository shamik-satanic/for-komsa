#include "Patient.h"

Patient::Patient(int id, bool sick, int arrivalTime)
        : id(id), sick(sick), arrivalTime(arrivalTime),
          startTime(-1), endTime(-1) {}

std::string Patient::getStatus() const {
    return sick ? "sick" : "healthy";
}

int Patient::totalTime() const {
    if (endTime < 0 || startTime < 0) return -1;
    return endTime - arrivalTime;
}
