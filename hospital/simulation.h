#ifndef HOSPITAL_SIMULATION_H
#define HOSPITAL_SIMULATION_H

#include <queue>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <windows.h>

#include "doctor.h"
#include "patient.h"
#include "room.h"
#include "logger.h"

class Simulation {
private:
    int N;
    int M;
    int T;
    int currentTime;
    int totalPatients;

    std::vector<Doctor> doctors;
    ExamRoom room;
    std::queue<Patient*> waiting;
    Logger logger;

    int nextArrivalTime;
    int infectionDelay;
    bool infectionPlanned;

    int randBetween(int minVal, int maxVal);
    bool randomBool();

public:
    Simulation(int N, int M, int T);
    void run(int maxTime);
};

#endif //HOSPITAL_SIMULATION_H
