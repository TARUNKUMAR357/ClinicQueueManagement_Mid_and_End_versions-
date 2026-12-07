#ifndef DOCTOR_H
#define DOCTOR_H

#include <string>
#include <iostream>

class Doctor {
private:
    int doctorId;
    std::string name;
    bool available;

public:
    Doctor();
    Doctor(int doctorId, const std::string& name);
    ~Doctor() = default;

    int getDoctorId() const;
    const std::string& getName() const;
    bool isAvailable() const;
    void setAvailable(bool value);
    void display(std::ostream& out = std::cout) const;
};

#endif
