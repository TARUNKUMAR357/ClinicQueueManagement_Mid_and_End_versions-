#include "Doctor.h"

Doctor::Doctor() : doctorId(1), name("Clinic Doctor"), available(true) {}
Doctor::Doctor(int doctorId, const std::string& name)
    : doctorId(doctorId), name(name), available(true) {}

int Doctor::getDoctorId() const { return doctorId; }
const std::string& Doctor::getName() const { return name; }
bool Doctor::isAvailable() const { return available; }
void Doctor::setAvailable(bool value) { available = value; }

void Doctor::display(std::ostream& out) const {
    out << "Doctor ID: " << doctorId << " | Name: " << name
        << " | Availability: " << (available ? "Available" : "Busy");
}
