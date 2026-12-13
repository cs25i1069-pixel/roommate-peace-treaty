#include "Chore.h"
#include <sstream>

// Default Constructor
Chore::Chore()
    : TreatyRecord("Chore"), taskDescription("General Cleaning"), isCompleted(false), assignedRoommate("Unassigned") {}

// Parameterized Constructor
Chore::Chore(const std::string& description, const std::string& assignedTo, bool status)
    : TreatyRecord("Chore"), taskDescription(description), isCompleted(status), assignedRoommate(assignedTo) {}

// Getters
std::string Chore::getDescription() const {
    return taskDescription;
}

bool Chore::getStatus() const noexcept {
    return isCompleted;
}

std::string Chore::getAssignedRoommate() const {
    return assignedRoommate;
}

// Setters
void Chore::setDescription(const std::string& description) {
    this->taskDescription = description;
}

void Chore::setStatus(bool status) noexcept {
    this->isCompleted = status;
}

void Chore::setAssignedRoommate(const std::string& assignedTo) {
    this->assignedRoommate = assignedTo;
}

// Mark chore as completed (noexcept)
void Chore::markAsCompleted() noexcept {
    isCompleted = true;
}

// Original display function preserved; delegates to virtual displayRecord
void Chore::displayChoreStatus() const {
    displayRecord(std::cout);
}

// Virtual function override (Runtime Polymorphism)
void Chore::displayRecord(std::ostream& os) const {
    std::string statusTag = isCompleted ? "[COMPLETED]" : "[ PENDING ]";
    printFormattedField(os, "Status", statusTag);
    printFormattedField(os, "Task", taskDescription);
    printFormattedField(os, "Assigned", assignedRoommate);
}

// Virtual function override returning concise summary via std::ostringstream
std::string Chore::getSummaryLine() const {
    std::ostringstream oss;
    oss << (isCompleted ? "[COMPLETED] " : "[ PENDING ] ")
        << taskDescription << " (" << assignedRoommate << ")";
    return oss.str();
}

// Overloaded stream insertion operator
std::ostream& operator<<(std::ostream& os, const Chore& chore) {
    chore.displayRecord(os);
    return os;
}
