#include "QueueManager.h"
#include "RecordStore.h"
#include "Token.h"
#include <cassert>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <iterator>
#include <sstream>
#include <stdexcept>
#include <type_traits>

int main() {
    static_assert(std::is_base_of<Person, Patient>::value, "Patient must publicly inherit Person");
    static_assert(std::is_base_of<Person, Doctor>::value, "Doctor must publicly inherit Person");
    static_assert(std::is_nothrow_destructible<QueueManager>::value, "QueueManager destructor must be noexcept");

    // Templates, operator overloading, and friend function/class access.
    Patient p1(1001, "Example One", 20, false);
    Patient p2(1002, "Example Two", 22, true);
    p1.setAge(21);
    p1.setPriority(true);
    p1.setName("Example One Updated");
    assert(p1.getAge() == 21 && p1.isPriority());
    assert(p1.getName() == "Example One Updated");
    Token t1(1, p1);
    Token t1Copy(1, p2);
    assert(t1 == t1Copy);
    assert(sameToken(t1, t1Copy));
    assert(TokenInspector::hasNumber(t1, 1));

    RecordStore<int> genericStore;
    genericStore.add(10);
    genericStore.add(20);
    const auto value = findMatching(genericStore.begin(), genericStore.end(),
                                    [](int item) { return item == 20; });
    assert(value != genericStore.end() && *value == 20);

    QueueManager manager;
    const int tokenNormal1 = manager.registerPatient("Normal One", 18, false);
    const int tokenPriority = manager.registerPatient("Priority One", 19, true);
    const int tokenNormal2 = manager.registerPatient("Normal Two", 24, false);
    assert(tokenNormal1 == 1 && tokenPriority == 2 && tokenNormal2 == 3);

    std::ostringstream waitingSearch;
    assert(manager.searchToken(tokenNormal1, waitingSearch));

    const auto initialQueue = manager.waitingSnapshot();
    assert(initialQueue.size() == 3);
    assert(initialQueue[0].tokenNumber == tokenPriority); // Priority first.
    assert(initialQueue[1].tokenNumber == tokenNormal1);  // FIFO among normal records.
    assert(initialQueue[2].tokenNumber == tokenNormal2);

    std::ostringstream actionOutput;
    assert(manager.callNextPatient(actionOutput));
    const auto active = manager.currentSnapshot();
    assert(active.has_value() && active->tokenNumber == tokenPriority);
    std::ostringstream activeSearch;
    assert(manager.searchToken(tokenPriority, activeSearch));
    std::ostringstream busyDirectory;
    manager.displayDirectory(busyDirectory);
    assert(busyDirectory.str().find("Availability: Busy") != std::string::npos);
    assert(!manager.callNextPatient(actionOutput)); // One consultation at a time.
    assert(manager.completeConsultation(actionOutput));
    assert(manager.completedCount() == 1);
    assert(!manager.currentSnapshot().has_value());

    std::ostringstream searchOutput;
    assert(manager.searchToken(tokenPriority, searchOutput));
    assert(searchOutput.str().find("Completed") != std::string::npos);
    searchOutput.str("");
    searchOutput.clear();
    assert(!manager.searchToken(9999, searchOutput));

    // Runtime polymorphism: directory output must dispatch to Patient and Doctor overrides.
    std::ostringstream directoryOutput;
    manager.displayDirectory(directoryOutput);
    assert(directoryOutput.str().find("Doctor ID:") != std::string::npos);
    assert(directoryOutput.str().find("Patient ID:") != std::string::npos);

    // Stream format state should be restored after formatted report output.
    std::ostringstream reportOutput;
    reportOutput.setf(std::ios::hex, std::ios::basefield);
    reportOutput.fill('*');
    const auto flagsBefore = reportOutput.flags();
    const char fillBefore = reportOutput.fill();
    const auto precisionBefore = reportOutput.precision();
    manager.displayReport(reportOutput);
    assert(reportOutput.flags() == flagsBefore);
    assert(reportOutput.fill() == fillBefore);
    assert(reportOutput.precision() == precisionBefore);

    // File output stream test.
    const auto reportPath = std::filesystem::temp_directory_path() / "clinic_queue_test_report.txt";
    std::ostringstream exportStatus;
    assert(manager.exportReport(reportPath.string(), exportStatus));
    std::ifstream reportFile(reportPath);
    assert(reportFile.good());
    const std::string reportContents((std::istreambuf_iterator<char>(reportFile)),
                                     std::istreambuf_iterator<char>());
    assert(reportContents.find("CLINIC REPORT") != std::string::npos);
    std::filesystem::remove(reportPath);

    // Exception handling plus catch-and-rethrow validation path.
    bool emptyNameCaught = false;
    bool invalidAgeCaught = false;
    try { manager.registerPatient("", 18, false); }
    catch (const std::invalid_argument&) { emptyNameCaught = true; }
    try { manager.registerPatient("Age Boundary", 121, false); }
    catch (const std::out_of_range&) { invalidAgeCaught = true; }
    bool longNameCaught = false;
    try { manager.registerPatient(std::string(81, 'N'), 18, false); }
    catch (const std::invalid_argument&) { longNameCaught = true; }
    assert(emptyNameCaught && invalidAgeCaught && longNameCaught);

    std::ostringstream noFileStatus;
    assert(!manager.exportReport("/this/path/does/not/exist/report.txt", noFileStatus));

    QueueManager emptyManager;
    std::ostringstream emptyOutput;
    assert(!emptyManager.callNextPatient(emptyOutput));
    assert(!emptyManager.completeConsultation(emptyOutput));

    const auto stats = manager.statistics();
    assert(stats.totalRegistered == 3);
    assert(stats.waiting == 2);
    assert(stats.completed == 1);
    assert(stats.inConsultation == 0);
    assert(stats.doctorAvailable);

    std::cout << "All clinic project tests passed.\n";
    return 0;
}
