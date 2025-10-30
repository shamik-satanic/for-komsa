#include "room.h"

ExamRoom::ExamRoom(int capacity)
        : capacity(capacity), isEmpty(true), currentType(false) {}

bool ExamRoom::canEnter(const Patient* p) const {
    if (inside.size() >= capacity)
        return false;

    if (isEmpty)
        return true;

    return (inside.front()->sick == p->sick);
}

void ExamRoom::addPatient(Patient* p) {
    if (inside.empty()) {
        isEmpty = false;
        currentType = p->sick;
    }
    inside.push_back(p);
}

void ExamRoom::removePatient(Patient* p) {
    inside.erase(std::remove(inside.begin(), inside.end(), p), inside.end());
    if (inside.empty()) {
        isEmpty = true;
    }
}

bool ExamRoom::hasPatients() const {
    return !inside.empty();
}

Patient* ExamRoom::getNextPatient() {
    if (inside.empty()) return nullptr;
    return inside.front();
}
