#include "QueueManager.h"
#include <fstream>
#include <iomanip>
#include <limits>
#include <memory>
#include <stdexcept>
#include <utility>

namespace {

class StreamStateGuard {
private:
    std::ostream& stream_;
    std::ios::fmtflags flags_;
    char fill_;
    std::streamsize precision_;

public:
    explicit StreamStateGuard(std::ostream& stream) noexcept
        : stream_(stream), flags_(stream.flags()), fill_(stream.fill()), precision_(stream.precision()) {}
    ~StreamStateGuard() noexcept {
        stream_.flags(flags_);
        stream_.fill(fill_);
        stream_.precision(precision_);
    }
};

TokenView makeView(const Token& token) {
    const Patient& patient = token.getPatient();
    return TokenView{token.getTokenNumber(), patient.getId(), patient.getName(),
                     patient.getAge(), patient.isPriority(), token.getStatus()};
}

} // namespace

QueueManager::Node::Node(const Token& value) : token(value), next(nullptr) {}

QueueManager::QueueManager()
    : head_(nullptr), completed_(), currentToken_(), doctor_(1, "Clinic Doctor"),
      directory_(), clinicReport_(), queueAudit_(), nextPatientId_(101),
      nextTokenNumber_(1), totalRegistered_(0) {}

QueueManager::~QueueManager() noexcept {
    currentToken_.reset();
    clearWaitingQueue();
    // directory_ owns polymorphic Person instances through unique_ptr.
}

void QueueManager::clearWaitingQueue() noexcept {
    while (head_ != nullptr) {
        Node* old = head_;
        head_ = head_->next;
        delete old;
    }
}

void QueueManager::validateRegistration(const std::string& name, int age) const {
    if (name.empty()) {
        throw std::invalid_argument("Patient name cannot be empty.");
    }
    if (name.size() > 80) {
        throw std::invalid_argument("Patient name must be at most 80 characters.");
    }
    if (age < 0 || age > 120) {
        throw std::out_of_range("Patient age must be between 0 and 120.");
    }
}

void QueueManager::insertNodeByPriority(Node* node) noexcept {
    if (node == nullptr) {
        return;
    }

    if (head_ == nullptr || (node->token.getPatient().isPriority() &&
                            !head_->token.getPatient().isPriority())) {
        node->next = head_;
        head_ = node;
        return;
    }

    Node* cursor = head_;
    while (cursor->next != nullptr) {
        const bool newPriority = node->token.getPatient().isPriority();
        const bool nextPriority = cursor->next->token.getPatient().isPriority();
        if (newPriority && !nextPriority) {
            break;
        }
        cursor = cursor->next;
    }
    node->next = cursor->next;
    cursor->next = node;
}

int QueueManager::registerPatient(const std::string& name, int age, bool priority) {
    try {
        validateRegistration(name, age);
    } catch (const std::exception&) {
        // Demonstrates rethrowing: the caller chooses the UI response.
        throw;
    }

    if (nextPatientId_ == std::numeric_limits<int>::max() ||
        nextTokenNumber_ == std::numeric_limits<int>::max()) {
        throw std::overflow_error("Patient or token identifier limit reached.");
    }

    Patient patient(nextPatientId_, name, age, priority);
    Token token(nextTokenNumber_, patient);

    // Prepare all potentially-throwing allocations before linking the new node.
    std::unique_ptr<Person> directoryEntry = std::make_unique<Patient>(patient);
    std::unique_ptr<Node> newNode(new Node(token)); // RAII guards the raw new allocation until the node is linked.
    directory_.push_back(std::move(directoryEntry));

    // Pointer relinking below is non-throwing; ownership transfers to the linked list.
    insertNodeByPriority(newNode.get());
    newNode.release();

    ++nextPatientId_;
    ++nextTokenNumber_;
    ++totalRegistered_;
    return token.getTokenNumber();
}

bool QueueManager::callNextPatient(std::ostream& out) {
    if (currentToken_ != nullptr) {
        out << "A consultation is already in progress. Complete it before calling another patient.\n";
        return false;
    }
    if (head_ == nullptr) {
        out << "The waiting queue is empty. No patient to call.\n";
        return false;
    }

    std::unique_ptr<Token> next = std::make_unique<Token>(head_->token);
    next->setStatus(TokenStatus::InConsultation);
    Node* selected = head_;
    head_ = head_->next;
    currentToken_ = std::move(next);
    doctor_.setAvailable(false);
    delete selected;

    out << "\nNow calling patient:\n" << *currentToken_ << '\n';
    return true;
}

bool QueueManager::completeConsultation(std::ostream& out) {
    if (currentToken_ == nullptr) {
        out << "There is no consultation in progress.\n";
        return false;
    }

    Token completedToken = *currentToken_;
    completedToken.setStatus(TokenStatus::Completed);
    completed_.add(completedToken); // If allocation fails, current consultation remains active.
    out << "Consultation completed:\n" << completedToken << '\n';
    currentToken_.reset();
    doctor_.setAvailable(true);
    return true;
}

bool QueueManager::searchToken(int tokenNumber, std::ostream& out) const {
    if (currentToken_ != nullptr && TokenInspector::hasNumber(*currentToken_, tokenNumber)) {
        out << *currentToken_ << '\n';
        return true;
    }
    for (Node* node = head_; node != nullptr; node = node->next) {
        if (TokenInspector::hasNumber(node->token, tokenNumber)) {
            out << node->token << '\n';
            return true;
        }
    }
    const auto found = findMatching(completed_.begin(), completed_.end(),
        [tokenNumber](const Token& token) { return TokenInspector::hasNumber(token, tokenNumber); });
    if (found != completed_.end()) {
        out << *found << '\n';
        return true;
    }
    out << "Token number " << tokenNumber << " was not found.\n";
    return false;
}

void QueueManager::displayWaitingQueue(std::ostream& out) const {
    queueAudit_.writeWaitingHeader(out);
    if (head_ == nullptr) {
        out << "No patients are waiting.\n";
    } else {
        for (Node* node = head_; node != nullptr; node = node->next) {
            out << node->token << '\n';
        }
    }
    out << std::string(46, '=') << '\n';
}

void QueueManager::displayCompleted(std::ostream& out) const {
    out << "\n====== COMPLETED CONSULTATIONS ======\n";
    if (completed_.empty()) {
        out << "No consultations completed yet.\n";
    } else {
        for (const Token& token : completed_) {
            out << token << '\n';
        }
    }
    out << "=====================================\n";
}

void QueueManager::displayDirectory(std::ostream& out) const {
    out << "\n========== CLINIC PEOPLE DIRECTORY ==========\n";
    // Dispatch through a base-class pointer uses Doctor::display at runtime.
    const Person* doctorPerson = &doctor_;
    doctorPerson->display(out);
    out << '\n';
    // These base-class pointers dispatch to Patient::display at runtime.
    for (const auto& person : directory_) {
        person->display(out);
        out << '\n';
    }
    out << std::string(48, '=') << '\n';
}

std::size_t QueueManager::waitingCount() const noexcept {
    std::size_t count = 0;
    for (Node* node = head_; node != nullptr; node = node->next) {
        ++count;
    }
    return count;
}

std::size_t QueueManager::completedCount() const noexcept { return completed_.size(); }
bool QueueManager::isWaitingEmpty() const noexcept { return head_ == nullptr; }

ClinicStatistics QueueManager::statistics() const noexcept {
    return ClinicStatistics{totalRegistered_, waitingCount(), currentToken_ ? 1U : 0U,
                            completed_.size(), doctor_.isAvailable()};
}

std::vector<TokenView> QueueManager::waitingSnapshot() const {
    std::vector<TokenView> result;
    result.reserve(waitingCount());
    for (Node* node = head_; node != nullptr; node = node->next) {
        result.push_back(makeView(node->token));
    }
    return result;
}

std::vector<TokenView> QueueManager::completedSnapshot() const {
    std::vector<TokenView> result;
    result.reserve(completed_.size());
    for (const Token& token : completed_) {
        result.push_back(makeView(token));
    }
    return result;
}

std::optional<TokenView> QueueManager::currentSnapshot() const {
    if (!currentToken_) {
        return std::nullopt;
    }
    return makeView(*currentToken_);
}

void QueueManager::displayReport(std::ostream& out) const {
    StreamStateGuard restoreState(out); // Demonstrates preserving stream format state.
    clinicReport_.writeHeader(out);
    out << std::left << std::setw(32) << "Total patients registered:" << totalRegistered_ << '\n'
        << std::setw(32) << "Patients waiting:" << waitingCount() << '\n'
        << std::setw(32) << "Currently in consultation:" << (currentToken_ ? 1 : 0) << '\n'
        << std::setw(32) << "Consultations completed:" << completedCount() << '\n'
        << std::setw(32) << "Doctor status:" << (doctor_.isAvailable() ? "Available" : "Busy") << '\n';
    out << std::right << std::setfill('=') << std::setw(48) << "" << std::setfill(' ') << '\n';
}

bool QueueManager::exportReport(const std::string& filename, std::ostream& statusOut) const {
    if (filename.empty()) {
        statusOut << "Report filename cannot be empty.\n";
        return false;
    }

    std::ofstream file(filename, std::ios::out | std::ios::trunc);
    if (!file.is_open()) {
        statusOut << "Unable to open " << filename << " for writing.\n";
        return false;
    }

    file << "CLINIC QUEUE AND TOKEN MANAGEMENT SYSTEM\n"
         << "=========================================\n";
    displayReport(file);
    displayWaitingQueue(file);
    displayCompleted(file);
    displayDirectory(file);
    file.flush();

    if (!file.good()) {
        statusOut << "An error occurred while writing the report file.\n";
        return false;
    }
    statusOut << "Report exported successfully to " << filename << ".\n";
    return true;
}

