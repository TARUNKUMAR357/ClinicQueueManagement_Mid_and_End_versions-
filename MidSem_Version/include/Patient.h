#ifndef PATIENT_H
#define PATIENT_H

#include <string>
#include <iostream>

class Patient {
private:
    int patientId;
    std::string name;
    int age;
    bool priority;

public:
    Patient();
    Patient(int patientId, const std::string& name, int age, bool priority);
    ~Patient() = default;

    void setName(const std::string& name);
    int getPatientId() const;
    const std::string& getName() const;
    int getAge() const;
    bool isPriority() const;
    void display(std::ostream& out = std::cout) const;
};

#endif
