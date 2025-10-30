#include "simulation.h"
#include <sstream>

Simulation::Simulation(int N, int M, int T)
        : N(N), M(M), T(T), currentTime(0), totalPatients(0),
          room(N), logger("log.txt"), infectionDelay(3), infectionPlanned(false) {

    srand(static_cast<unsigned>(time(nullptr)));

    for (int i = 0; i < M; ++i)
        doctors.emplace_back(i + 1);

    nextArrivalTime = 0;
}

int Simulation::randBetween(int minVal, int maxVal) {
    return minVal + rand() % (maxVal - minVal + 1);
}

bool Simulation::randomBool() {
    return rand() % 2 == 0;
}

void Simulation::run(int maxTime) {
    for (currentTime = 0; currentTime < maxTime; ++currentTime) {
        std::ostringstream logmsg;

        if (currentTime == nextArrivalTime) {
            bool sick = randomBool();
            Patient* p = new Patient(++totalPatients, sick, currentTime);
            logmsg << "[" << currentTime << "] Patient " << p->id
                   << " arrived (" << p->getStatus() << ")";
            logger.log(logmsg.str());
            logmsg.str(""); logmsg.clear();

            if (room.canEnter(p)) {
                room.addPatient(p);
                logger.log("    -> Entered exam room");
            } else {
                waiting.push(p);
                logger.log("    -> Joined queue (" + std::to_string(waiting.size()) + ")");
                if (p->sick && !infectionPlanned) {
                    infectionPlanned = true;
                    logger.log("    -> Infection will spread in "
                               + std::to_string(infectionDelay) + " time units");
                }
            }

            nextArrivalTime += randBetween(1, 3);
        }

        if (infectionPlanned && currentTime % infectionDelay == 0 && !waiting.empty()) {
            bool sickInQueue = false;
            std::queue<Patient*> temp = waiting;
            while (!temp.empty()) {
                if (temp.front()->sick) sickInQueue = true;
                temp.pop();
            }

            if (sickInQueue) {
                int infectedCount = 0;
                std::queue<Patient*> newQueue;
                while (!waiting.empty()) {
                    Patient* q = waiting.front();
                    waiting.pop();
                    if (!q->sick) {
                        q->sick = true;
                        infectedCount++;
                    }
                    newQueue.push(q);
                }
                waiting = newQueue;

                logger.log("[" + std::to_string(currentTime) + "] Queue infected! Newly sick: "
                           + std::to_string(infectedCount));
            }
            infectionPlanned = false;
        }

        for (auto& d : doctors) {
            if (d.isFree(currentTime) && room.hasPatients()) {
                Patient* p = room.getNextPatient();
                if (!p) continue;
                room.removePatient(p);

                int duration = randBetween(1, T);
                d.startConsultation(currentTime + duration);
                p->startTime = currentTime;
                p->endTime = currentTime + duration;

                logger.log("[" + std::to_string(currentTime) + "] Doctor "
                           + std::to_string(d.id) + " started consultation with Patient "
                           + std::to_string(p->id) + " (" + std::to_string(duration) + " units)");
            }
        }

        for (auto& d : doctors) {
            if (d.busy && d.freeAt == currentTime) {
                d.finishConsultation();
                logger.log("[" + std::to_string(currentTime) + "] Doctor "
                           + std::to_string(d.id) + " finished consultation");
            }
        }

        while (!waiting.empty()) {
            Patient* q = waiting.front();
            if (room.canEnter(q)) {
                room.addPatient(q);
                waiting.pop();
                logger.log("[" + std::to_string(currentTime) + "] Patient "
                           + std::to_string(q->id) + " entered room from queue");
            } else break;
        }

        Sleep(200);
    }
}