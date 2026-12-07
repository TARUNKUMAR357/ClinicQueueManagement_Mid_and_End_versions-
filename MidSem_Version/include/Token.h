#ifndef TOKEN_H
#define TOKEN_H

#include "Patient.h"
#include <string>
#include <iostream>

enum class TokenStatus { Waiting, InConsultation, Completed };

class Token {
private:
    int tokenNumber;
    Patient patient;
    TokenStatus status;

    friend bool sameToken(const Token& left, const Token& right);

public:
    Token();
    Token(int tokenNumber, const Patient& patient);
    ~Token() = default;

    int getTokenNumber() const;
    const Patient& getPatient() const;
    TokenStatus getStatus() const;
    void setStatus(TokenStatus newStatus);
    static std::string statusToString(TokenStatus status);
    void display(std::ostream& out = std::cout) const;

    bool operator==(const Token& other) const;
    friend std::ostream& operator<<(std::ostream& out, const Token& token);
};

bool sameToken(const Token& left, const Token& right);

#endif
