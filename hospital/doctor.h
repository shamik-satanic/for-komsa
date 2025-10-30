#ifndef HOSPITAL_DOCTOR_H
#define HOSPITAL_DOCTOR_H

class Doctor {
public:
    int id;
    bool busy;
    int freeAt;

    Doctor(int id);

    bool isFree(int currentTime) const;

    void startConsultation(int endTime);

    void finishConsultation();
};

#endif //HOSPITAL_DOCTOR_H
