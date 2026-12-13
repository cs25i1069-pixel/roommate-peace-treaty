#include "Roommate.h"
#include <sstream>

// Default Constructor
Roommate::Roommate()
    : TreatyRecord("Roommate"), name("Unknown"), contact("N/A"), roomNumber("Unassigned") {}

// Parameterized Constructor
Roommate::Roommate(const std::string& name, const std::string& contact, const std::string& roomNumber)
    : TreatyRecord("Roommate"), name(name), contact(contact), roomNumber(roomNumber) {}

// Getters
std::string Roommate::getName() const {
    return name;
}

std::string Roommate::getContact() const {
    return contact;
}

std::string Roommate::getRoomNumber() const {
    return roomNumber;
}

// Setters
void Roommate::setName(const std::string& name) {
    this->name = name;
}

void Roommate::setContact(const std::string& contact) {
    this->contact = contact;
}

void Roommate::setRoomNumber(const std::string& roomNumber) {
    this->roomNumber = roomNumber;
}

// Original display function preserved; delegates to polymorphic stream display
void Roommate::displayDetails() const {
    displayRecord(std::cout);
}

// Virtual function override (Runtime Polymorphism) using protected TreatyRecord helper & stream manipulators
void Roommate::displayRecord(std::ostream& os) const {
    printFormattedField(os, "Name", name);
    printFormattedField(os, "Contact", contact);
    printFormattedField(os, "Room / Bed", roomNumber);
}

// Virtual function override returning concise summary via std::ostringstream
std::string Roommate::getSummaryLine() const {
    std::ostringstream oss;
    oss << name << " (" << roomNumber << ")";
    return oss.str();
}

// Overloaded stream insertion operator
std::ostream& operator<<(std::ostream& os, const Roommate& roommate) {
    roommate.displayRecord(os);
    return os;
}
