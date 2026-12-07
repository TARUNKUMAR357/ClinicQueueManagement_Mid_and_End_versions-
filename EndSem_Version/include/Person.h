#ifndef CLINIC_PERSON_H
#define CLINIC_PERSON_H

#include <iosfwd>
#include <string>

// Abstract base class. Patient and Doctor publicly inherit this interface.
class Person {
protected:
    int id_;
    std::string name_;

public:
    Person(int id, const std::string& name);
    virtual ~Person() noexcept;

    int getId() const noexcept;
    const std::string& getName() const noexcept;
    void setName(const std::string& name);

    // Pure virtual function enables runtime polymorphism.
    virtual void display(std::ostream& out) const = 0;
};

#endif
