#ifndef CLINIC_DOCTOR_H
#define CLINIC_DOCTOR_H

#include "Person.h"

class Doctor : public Person {
private:
    bool available_;

public:
    Doctor();
    Doctor(int doctorId, const std::string& name);
    ~Doctor() override;

    bool isAvailable() const noexcept;
    void setAvailable(bool value) noexcept;
    void display(std::ostream& out) const override;
};

#endif
