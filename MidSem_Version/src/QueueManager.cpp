#include "QueueManager.h"
#include <iostream>
#include <string>

QueueManager::Node::Node(const Token& token) : token(token), next(nullptr) {}

QueueManager::QueueManager()
    : head(nullptr), completed(), currentToken(nullptr), doctor(1, "Clinic Doctor"),
      nextPatientId(101), nextTokenNumber(1), totalRegistered(0) {}

QueueManager::~QueueManager() {
    delete currentToken;
    currentToken = nullptr;
    clearWaitingQueue();
}

void QueueManager::clearWaitingQueue() {
    while (head != nullptr) {
        Node* old = head;
        head = head->next;
        delete old;
    }
}

bool QueueManager::tokenExists(int tokenNumber) const {
    if (currentToken != nullptr && currentToken->getTokenNumber() == tokenNumber)
        return true;
    for (Node* node = head; node != nullptr; node = node->next)
        if (node->token.getTokenNumber() == tokenNumber) return true;
    for (const Token& token : completed)
        if (token.getTokenNumber() == tokenNumber) return true;
    return false;
}

QueueManager::Node* QueueManager::findWaitingNode(int tokenNumber) const {
    for (Node* node = head; node != nullptr; node = node->next)
        if (node->token.getTokenNumber() == tokenNumber) return node;
    return nullptr;
}

void QueueManager::insertByPriority(const Token& token) {
    Node* newNode = new Node(token);
    // Priority tokens are inserted before normal tokens. Within each group, FIFO is preserved.
    if (head == nullptr || (token.getPatient().isPriority() &&
                            !head->token.getPatient().isPriority())) {
        newNode->next = head;
        head = newNode;
        return;
    }
    Node* cursor = head;
    while (cursor->next != nullptr) {
        const bool newIsPriority = token.getPatient().isPriority();
        const bool nextIsPriority = cursor->next->token.getPatient().isPriority();
        if (newIsPriority && !nextIsPriority) break;
        cursor = cursor->next;
    }
    newNode->next = cursor->next;
    cursor->next = newNode;
}

int QueueManager::registerPatient(const std::string& name, int age, bool priority) {
    Patient patient(nextPatientId++, name, age, priority);
    Token token(nextTokenNumber++, patient);
    insertByPriority(token);
    ++totalRegistered;
    return token.getTokenNumber();
}

bool QueueManager::callNextPatient(std::ostream& out) {
    if (currentToken != nullptr) {
        out << "A consultation is already in progress. Complete it before calling another patient.\n";
        return false;
    }
    if (head == nullptr) {
        out << "The waiting queue is empty. No patient to call.\n";
        return false;
    }
    Node* selected = head;
    head = head->next;
    selected->token.setStatus(TokenStatus::InConsultation);
    currentToken = new Token(selected->token);
    doctor.setAvailable(false);
    out << "\nNow calling patient:\n" << *currentToken << "\n";
    delete selected;
    return true;
}

bool QueueManager::completeConsultation(std::ostream& out) {
    if (currentToken == nullptr) {
        out << "There is no consultation in progress.\n";
        return false;
    }
    currentToken->setStatus(TokenStatus::Completed);
    completed.push_back(*currentToken);
    out << "Consultation completed:\n" << *currentToken << "\n";
    delete currentToken;
    currentToken = nullptr;
    doctor.setAvailable(true);
    return true;
}

bool QueueManager::searchToken(int tokenNumber, std::ostream& out) const {
    if (currentToken != nullptr && currentToken->getTokenNumber() == tokenNumber) {
        out << *currentToken << "\n";
        return true;
    }
    Node* waiting = findWaitingNode(tokenNumber);
    if (waiting != nullptr) {
        out << waiting->token << "\n";
        return true;
    }
    for (const Token& token : completed) {
        if (token.getTokenNumber() == tokenNumber) {
            out << token << "\n";
            return true;
        }
    }
    out << "Token number " << tokenNumber << " was not found.\n";
    return false;
}

void QueueManager::displayWaitingQueue(std::ostream& out) const {
    out << "\n========== WAITING QUEUE ==========\n";
    if (head == nullptr) {
        out << "No patients are waiting.\n";
    } else {
        for (Node* node = head; node != nullptr; node = node->next)
            out << node->token << "\n";
    }
    out << "===================================\n";
}

void QueueManager::displayCompleted(std::ostream& out) const {
    out << "\n====== COMPLETED CONSULTATIONS ======\n";
    if (completed.empty()) {
        out << "No consultations completed yet.\n";
    } else {
        for (const Token& token : completed) out << token << "\n";
    }
    out << "=====================================\n";
}

std::size_t QueueManager::waitingCount() const {
    std::size_t count = 0;
    for (Node* node = head; node != nullptr; node = node->next) ++count;
    return count;
}

std::size_t QueueManager::completedCount() const { return completed.size(); }
bool QueueManager::isWaitingEmpty() const { return head == nullptr; }

void QueueManager::displayReport(std::ostream& out) const {
    out << "\n============= CLINIC REPORT =============\n";
    out << "Total patients registered: " << totalRegistered << "\n";
    out << "Patients waiting: " << waitingCount() << "\n";
    out << "Currently in consultation: " << (currentToken != nullptr ? 1 : 0) << "\n";
    out << "Consultations completed: " << completedCount() << "\n";
    out << "Doctor status: " << (doctor.isAvailable() ? "Available" : "Busy") << "\n";
    out << "=========================================\n";
}
