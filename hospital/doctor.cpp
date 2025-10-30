#include "Doctor.h"

Doctor::Doctor(int id)
        : id(id), busy(false), freeAt(0) {}

bool Doctor::isFree(int currentTime) const {
    return !busy || currentTime >= freeAt;
}

void Doctor::startConsultation(int endTime) {
    busy = true;
    freeAt = endTime;
}

void Doctor::finishConsultation() {
    busy = false;
}
