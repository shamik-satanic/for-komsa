#ifndef HOSPITAL_PATIENT_H
#define HOSPITAL_PATIENT_H

#include <string>

class Patient {
public:
    int id;
    bool sick;
    int arrivalTime;
    int startTime;
    int endTime;

    Patient(int id, bool sick, int arrivalTime);

    std::string getStatus() const;

    int totalTime() const;
};


#endif //HOSPITAL_PATIENT_H
