#include "QueueManager.h"
#include <iomanip>
#include <iostream>
#include <limits>
#include <optional>
#include <stdexcept>
#include <string>

namespace {

std::optional<int> readInt(const std::string& prompt, int minValue, int maxValue) {
    while (true) {
        std::cout << prompt;
        int value{};
        if (std::cin >> value) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            if (value >= minValue && value <= maxValue) {
                return value;
            }
            std::cout << "Enter a value from " << minValue << " to " << maxValue << ".\n";
        } else {
            if (std::cin.eof()) {
                return std::nullopt; // EOF must terminate instead of looping forever.
            }
            std::cout << "Invalid input. Enter an integer.\n";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
    }
}

std::optional<std::string> readName(const std::string& prompt) {
    while (true) {
        std::cout << prompt;
        std::string value;
        if (!std::getline(std::cin, value)) {
            return std::nullopt;
        }
        const auto first = value.find_first_not_of(" \t");
        const auto last = value.find_last_not_of(" \t");
        if (first != std::string::npos) {
            value = value.substr(first, last - first + 1);
            if (value.size() <= 80) {
                return value;
            }
        }
        std::cout << "Name cannot be empty and must be at most 80 characters.\n";
    }
}

void showMenu() {
    std::cout << '\n' << std::setfill('=') << std::setw(52) << "" << std::setfill(' ') << '\n'
              << "       CLINIC QUEUE AND TOKEN MANAGEMENT SYSTEM\n"
              << std::setfill('=') << std::setw(52) << "" << std::setfill(' ') << '\n'
              << "1. Register new patient\n"
              << "2. View waiting queue\n"
              << "3. Call next patient\n"
              << "4. Complete consultation\n"
              << "5. Search by token number\n"
              << "6. View completed consultations\n"
              << "7. Display clinic report\n"
              << "8. Export report to text file\n"
              << "9. Display clinic people directory\n"
              << "10. Exit\n";
}

} // namespace

int main() {
    QueueManager manager;
    std::cout << "Welcome to the Clinic Queue and Token Management System.\n";

    bool running = true;
    while (running) {
        showMenu();
        const auto choice = readInt("Enter your choice (1-10): ", 1, 10);
        if (!choice) {
            std::cout << "\nInput ended. Exiting safely.\n";
            break;
        }

        try {
            switch (*choice) {
                case 1: {
                    const auto name = readName("Patient name: ");
                    if (!name) { running = false; break; }
                    const auto age = readInt("Patient age (0-120): ", 0, 120);
                    if (!age) { running = false; break; }
                    const auto priority = readInt("Priority case? (1 = Yes, 0 = No): ", 0, 1);
                    if (!priority) { running = false; break; }
                    const int token = manager.registerPatient(*name, *age, *priority == 1);
                    std::cout << "Patient registered successfully. Token number: " << token << '\n';
                    if (*priority == 1) {
                        std::cout << "Priority is a demonstration setting, not medical triage advice.\n";
                    }
                    break;
                }
                case 2:
                    manager.displayWaitingQueue(std::cout);
                    break;
                case 3:
                    manager.callNextPatient(std::cout);
                    break;
                case 4:
                    manager.completeConsultation(std::cout);
                    break;
                case 5: {
                    const auto token = readInt("Enter token number: ", 1, 1000000000);
                    if (!token) { running = false; break; }
                    manager.searchToken(*token, std::cout);
                    break;
                }
                case 6:
                    manager.displayCompleted(std::cout);
                    break;
                case 7:
                    manager.displayReport(std::cout);
                    break;
                case 8:
                    manager.exportReport("clinic_report.txt", std::cout);
                    break;
                case 9:
                    manager.displayDirectory(std::cout);
                    break;
                case 10:
                    running = false;
                    std::cout << "Exiting. Waiting-queue nodes will be released. Goodbye.\n";
                    break;
                default:
                    break;
            }
        } catch (const std::exception& error) {
            std::cerr << "Operation could not be completed: " << error.what() << '\n';
        }
    }
    return 0;
}
