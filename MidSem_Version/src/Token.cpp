#include "Token.h"

Token::Token() : tokenNumber(0), patient(), status(TokenStatus::Waiting) {}
Token::Token(int tokenNumber, const Patient& patient)
    : tokenNumber(tokenNumber), patient(patient), status(TokenStatus::Waiting) {}

int Token::getTokenNumber() const { return tokenNumber; }
const Patient& Token::getPatient() const { return patient; }
TokenStatus Token::getStatus() const { return status; }
void Token::setStatus(TokenStatus newStatus) { status = newStatus; }

std::string Token::statusToString(TokenStatus status) {
    switch (status) {
        case TokenStatus::Waiting: return "Waiting";
        case TokenStatus::InConsultation: return "In Consultation";
        case TokenStatus::Completed: return "Completed";
    }
    return "Unknown";
}

void Token::display(std::ostream& out) const {
    out << "Token: " << tokenNumber << " | ";
    patient.display(out);
    out << " | Status: " << statusToString(status);
}

bool Token::operator==(const Token& other) const {
    return tokenNumber == other.tokenNumber;
}

std::ostream& operator<<(std::ostream& out, const Token& token) {
    token.display(out);
    return out;
}

bool sameToken(const Token& left, const Token& right) {
    return left.tokenNumber == right.tokenNumber;
}
