#ifndef CLINIC_TOKEN_H
#define CLINIC_TOKEN_H

#include "Patient.h"
#include <iosfwd>
#include <string>

enum class TokenStatus { Waiting, InConsultation, Completed };

class TokenInspector;

// Composition: a Token owns its Patient value as a member object.
class Token {
private:
    int tokenNumber_;
    Patient patient_;
    TokenStatus status_;

    friend bool sameToken(const Token& left, const Token& right);
    friend class TokenInspector;

public:
    Token();
    Token(int tokenNumber, const Patient& patient);

    int getTokenNumber() const noexcept;
    const Patient& getPatient() const noexcept;
    TokenStatus getStatus() const noexcept;
    void setStatus(TokenStatus newStatus) noexcept;
    static std::string statusToString(TokenStatus status);
    void display(std::ostream& out) const;

    bool operator==(const Token& other) const noexcept;
    friend std::ostream& operator<<(std::ostream& out, const Token& token);
};

// Friend function demonstration.
bool sameToken(const Token& left, const Token& right);

// Friend class demonstration: controlled access to Token's private token number.
class TokenInspector {
public:
    static bool hasNumber(const Token& token, int number) noexcept;
};

#endif
