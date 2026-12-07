#include "Token.h"
#include <ostream>

Token::Token() : tokenNumber_(0), patient_(), status_(TokenStatus::Waiting) {}
Token::Token(int tokenNumber, const Patient& patient)
    : tokenNumber_(tokenNumber), patient_(patient), status_(TokenStatus::Waiting) {}

int Token::getTokenNumber() const noexcept { return tokenNumber_; }
const Patient& Token::getPatient() const noexcept { return patient_; }
TokenStatus Token::getStatus() const noexcept { return status_; }
void Token::setStatus(TokenStatus newStatus) noexcept { status_ = newStatus; }

std::string Token::statusToString(TokenStatus status) {
    switch (status) {
        case TokenStatus::Waiting: return "Waiting";
        case TokenStatus::InConsultation: return "In Consultation";
        case TokenStatus::Completed: return "Completed";
    }
    return "Unknown";
}

void Token::display(std::ostream& out) const {
    out << "Token: " << tokenNumber_ << " | ";
    patient_.display(out);
    out << " | Status: " << statusToString(status_);
}

bool Token::operator==(const Token& other) const noexcept {
    return tokenNumber_ == other.tokenNumber_;
}

std::ostream& operator<<(std::ostream& out, const Token& token) {
    token.display(out);
    return out;
}

bool sameToken(const Token& left, const Token& right) {
    return left.tokenNumber_ == right.tokenNumber_;
}

bool TokenInspector::hasNumber(const Token& token, int number) noexcept {
    return token.tokenNumber_ == number;
}
