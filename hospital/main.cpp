#include "simulation.h"

int main() {
    Simulation sim(3, 2, 5); //база
    //Simulation sim(3, 1, 5); //перегрузка
    //Simulation sim(5, 5, 3);//быстрота

    sim.run(50);
    return 0;
}
