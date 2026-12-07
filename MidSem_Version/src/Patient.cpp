#include "Patient.h"
#include <utility>

Patient::Patient() : patientId(0), name(""), age(0), priority(false) {}

Patient::Patient(int patientId, const std::string& name, int age, bool priority)
    : patientId(patientId), name(name), age(age), priority(priority) {}

void Patient::setName(const std::string& name) {
    this->name = name;
}

int Patient::getPatientId() const { return patientId; }
const std::string& Patient::getName() const { return name; }
int Patient::getAge() const { return age; }
bool Patient::isPriority() const { return priority; }

void Patient::display(std::ostream& out) const {
    out << "Patient ID: " << patientId
        << " | Name: " << name
        << " | Age: " << age
        << " | Priority: " << (priority ? "Yes" : "No");
}
