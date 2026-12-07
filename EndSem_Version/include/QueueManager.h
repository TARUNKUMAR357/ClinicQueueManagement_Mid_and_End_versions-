#ifndef CLINIC_QUEUE_MANAGER_H
#define CLINIC_QUEUE_MANAGER_H

#include "Doctor.h"
#include "Patient.h"
#include "RecordStore.h"
#include "ReportFormatter.h"
#include "Token.h"
#include <cstddef>
#include <iosfwd>
#include <memory>
#include <optional>
#include <string>
#include <vector>

struct TokenView {
    int tokenNumber{};
    int patientId{};
    std::string patientName;
    int age{};
    bool priority{};
    TokenStatus status{TokenStatus::Waiting};
};

struct ClinicStatistics {
    std::size_t totalRegistered{};
    std::size_t waiting{};
    std::size_t inConsultation{};
    std::size_t completed{};
    bool doctorAvailable{true};
};

class QueueManager {
private:
    // Explicit linked-list node allocation is retained to demonstrate manual memory management.
    struct Node {
        Token token;
        Node* next;
        explicit Node(const Token& value);
    };

    Node* head_;
    RecordStore<Token> completed_;
    std::unique_ptr<Token> currentToken_;
    Doctor doctor_;
    std::vector<std::unique_ptr<Person>> directory_;
    ClinicReport clinicReport_;
    QueueAudit queueAudit_;
    int nextPatientId_;
    int nextTokenNumber_;
    std::size_t totalRegistered_;

    void insertNodeByPriority(Node* node) noexcept;
    void clearWaitingQueue() noexcept;
    void validateRegistration(const std::string& name, int age) const;

public:
    QueueManager();
    ~QueueManager() noexcept;

    QueueManager(const QueueManager&) = delete;
    QueueManager& operator=(const QueueManager&) = delete;
    QueueManager(QueueManager&&) = delete;
    QueueManager& operator=(QueueManager&&) = delete;

    int registerPatient(const std::string& name, int age, bool priority);
    bool callNextPatient(std::ostream& out);
    bool completeConsultation(std::ostream& out);
    bool searchToken(int tokenNumber, std::ostream& out) const;
    void displayWaitingQueue(std::ostream& out) const;
    void displayCompleted(std::ostream& out) const;
    void displayDirectory(std::ostream& out) const;
    void displayReport(std::ostream& out) const;
    bool exportReport(const std::string& filename, std::ostream& statusOut) const;

    std::vector<TokenView> waitingSnapshot() const;
    std::vector<TokenView> completedSnapshot() const;
    std::optional<TokenView> currentSnapshot() const;
    ClinicStatistics statistics() const noexcept;
    bool isWaitingEmpty() const noexcept;
    std::size_t waitingCount() const noexcept;
    std::size_t completedCount() const noexcept;
};

#endif
