#include "QueueManager.h"
#include <iostream>
#include <limits>
#include <string>
#include <cctype>

namespace {
    int readInt(const std::string& prompt, int minValue, int maxValue) {
        int value;
        while (true) {
            std::cout << prompt;
            if (std::cin >> value && value >= minValue && value <= maxValue) {
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                return value;
            }
            std::cout << "Invalid input. Enter a number from " << minValue
                      << " to " << maxValue << ".\n";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
    }

    std::string readName(const std::string& prompt) {
        std::string value;
        while (true) {
            std::cout << prompt;
            std::getline(std::cin, value);
            const auto first = value.find_first_not_of(" \t");
            const auto last = value.find_last_not_of(" \t");
            if (first != std::string::npos) {
                value = value.substr(first, last - first + 1);
                if (value.size() <= 80) return value;
            }
            std::cout << "Name cannot be empty and must be at most 80 characters.\n";
        }
    }

    void showMenu() {
        std::cout << "\n============================================\n"
                  << " CLINIC QUEUE AND TOKEN MANAGEMENT SYSTEM\n"
                  << "============================================\n"
                  << "1. Register new patient\n"
                  << "2. View waiting queue\n"
                  << "3. Call next patient\n"
                  << "4. Complete consultation\n"
                  << "5. Search by token number\n"
                  << "6. View completed consultations\n"
                  << "7. Display clinic report\n"
                  << "8. Exit\n";
    }
}

int main() {
    QueueManager manager;
    bool running = true;

    std::cout << "Welcome to the Clinic Queue and Token Management System.\n";
    while (running) {
        showMenu();
        const int choice = readInt("Enter your choice (1-8): ", 1, 8);
        switch (choice) {
            case 1: {
                const std::string name = readName("Patient name: ");
                const int age = readInt("Patient age (0-120): ", 0, 120);
                const int priorityChoice = readInt("Priority case? (1 = Yes, 0 = No): ", 0, 1);
                const int token = manager.registerPatient(name, age, priorityChoice == 1);
                std::cout << "Patient registered successfully. Token number: " << token << "\n";
                if (priorityChoice == 1)
                    std::cout << "Priority status is a demonstration setting, not medical triage advice.\n";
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
                const int token = readInt("Enter token number: ", 1, 1000000000);
                manager.searchToken(token, std::cout);
                break;
            }
            case 6:
                manager.displayCompleted(std::cout);
                break;
            case 7:
                manager.displayReport(std::cout);
                break;
            case 8:
                running = false;
                std::cout << "Exiting. Dynamically allocated waiting-queue nodes will be cleaned up. Goodbye.\n";
                break;
        }
    }
    return 0;
}
