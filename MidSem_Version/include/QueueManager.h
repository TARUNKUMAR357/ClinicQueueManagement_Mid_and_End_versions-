#ifndef QUEUE_MANAGER_H
#define QUEUE_MANAGER_H

#include "Patient.h"
#include "Token.h"
#include "Doctor.h"
#include <cstddef>
#include <vector>
#include <iosfwd>

class QueueManager {
private:
    struct Node {
        Token token;
        Node* next;
        explicit Node(const Token& token);
    };

    Node* head;
    std::vector<Token> completed;
    Token* currentToken;
    Doctor doctor;
    int nextPatientId;
    int nextTokenNumber;
    int totalRegistered;

    bool tokenExists(int tokenNumber) const;
    Node* findWaitingNode(int tokenNumber) const;
    void insertByPriority(const Token& token);
    void clearWaitingQueue();

public:
    QueueManager();
    ~QueueManager();

    // Raw linked-list ownership is managed by this class; copying is disabled.
    QueueManager(const QueueManager&) = delete;
    QueueManager& operator=(const QueueManager&) = delete;

    int registerPatient(const std::string& name, int age, bool priority);
    bool callNextPatient(std::ostream& out);
    bool completeConsultation(std::ostream& out);
    bool searchToken(int tokenNumber, std::ostream& out) const;
    void displayWaitingQueue(std::ostream& out) const;
    void displayCompleted(std::ostream& out) const;
    void displayReport(std::ostream& out) const;
    bool isWaitingEmpty() const;
    std::size_t waitingCount() const;
    std::size_t completedCount() const;
};

#endif
