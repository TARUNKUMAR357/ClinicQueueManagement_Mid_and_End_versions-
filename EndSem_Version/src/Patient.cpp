#include "Patient.h"
#include <ostream>
#include <stdexcept>

Patient::Patient() : Person(0, "Unknown"), age_(0), priority_(false) {}

Patient::Patient(int patientId, const std::string& name, int age, bool priority)
    : Person(patientId, name), age_(age), priority_(priority) {
    if (age < 0 || age > 120) {
        throw std::out_of_range("Patient age must be between 0 and 120.");
    }
}

Patient::~Patient() = default;
int Patient::getAge() const noexcept { return age_; }
bool Patient::isPriority() const noexcept { return priority_; }

void Patient::setAge(int age) {
    if (age < 0 || age > 120) {
        throw std::out_of_range("Patient age must be between 0 and 120.");
    }
    this->age_ = age; // Explicit use of the this pointer.
}

void Patient::setPriority(bool priority) noexcept { this->priority_ = priority; }

void Patient::display(std::ostream& out) const {
    // id_ and name_ are protected members inherited from Person.
    out << "Patient ID: " << id_ << " | Name: " << name_
        << " | Age: " << age_ << " | Priority: " << (priority_ ? "Yes" : "No");
}
