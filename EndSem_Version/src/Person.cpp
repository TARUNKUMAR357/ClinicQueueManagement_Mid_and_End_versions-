#include "Person.h"
#include <stdexcept>

Person::Person(int id, const std::string& name) : id_(id), name_(name) {
    if (name.empty()) {
        throw std::invalid_argument("Person name cannot be empty.");
    }
}

Person::~Person() noexcept = default;
int Person::getId() const noexcept { return id_; }
const std::string& Person::getName() const noexcept { return name_; }

void Person::setName(const std::string& name) {
    if (name.empty()) {
        throw std::invalid_argument("Name cannot be empty.");
    }
    this->name_ = name; // Explicit use of the this pointer.
}
