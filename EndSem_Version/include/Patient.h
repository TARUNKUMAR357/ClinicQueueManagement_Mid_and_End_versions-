#ifndef CLINIC_PATIENT_H
#define CLINIC_PATIENT_H

#include "Person.h"

class Patient : public Person {
private:
    int age_;
    bool priority_;

public:
    Patient();
    Patient(int patientId, const std::string& name, int age, bool priority);
    ~Patient() override;

    int getAge() const noexcept;
    bool isPriority() const noexcept;
    void setAge(int age);
    void setPriority(bool priority) noexcept;
    void display(std::ostream& out) const override;
};

#endif
