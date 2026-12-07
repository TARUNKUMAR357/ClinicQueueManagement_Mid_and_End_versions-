#include "Doctor.h"
#include <ostream>

Doctor::Doctor() : Person(1, "Clinic Doctor"), available_(true) {}
Doctor::Doctor(int doctorId, const std::string& name)
    : Person(doctorId, name), available_(true) {}
Doctor::~Doctor() = default;

bool Doctor::isAvailable() const noexcept { return available_; }
void Doctor::setAvailable(bool value) noexcept { available_ = value; }

void Doctor::display(std::ostream& out) const {
    out << "Doctor ID: " << id_ << " | Name: " << name_
        << " | Availability: " << (available_ ? "Available" : "Busy");
}
