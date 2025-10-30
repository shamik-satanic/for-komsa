#ifndef HOSPITAL_ROOM_H
#define HOSPITAL_ROOM_H

#include <vector>
#include <algorithm>
#include "Patient.h"

class ExamRoom {
public:
    int capacity;
    std::vector<Patient*> inside;
    bool isEmpty;
    bool currentType;

    ExamRoom(int capacity);

    bool canEnter(const Patient* p) const;

    void addPatient(Patient* p);

    void removePatient(Patient* p);

    bool hasPatients() const;

    Patient* getNextPatient();
};

#endif //HOSPITAL_ROOM_H
