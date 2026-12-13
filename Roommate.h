#ifndef ROOMMATE_H
#define ROOMMATE_H

#include <string>
#include <iostream>
#include <iomanip>

#include "TreatyRecord.h"

/**
 * @class Roommate
 * @brief Represents an individual roommate residing in the shared apartment.
 *
 * Mid-Semester OOP Principles Preserved:
 * - Encapsulation: Data members are kept private with public getters/setters.
 * - Constructors: Default and parameterized constructors.
 *
 * Post-Mid-Semester Syllabus Extensions:
 * - Public Inheritance: Roommate publicly inherits from TreatyRecord (IS-A TreatyRecord).
 * - Virtual Functions & Function Overriding: Overrides displayRecord() and getSummaryLine().
 * - Exception Specification (noexcept): Virtual destructor marked noexcept.
 * - Output Stream Overloading: Overloaded operator<< for std::ostream output.
 */
class Roommate : public TreatyRecord {
private:
    std::string name;        // Full name of the roommate
    std::string contact;     // Contact details (phone number or email)
    std::string roomNumber;  // Assigned room/bedroom identifier

public:
    // Default Constructor: Initializes members to safe default placeholder values
    Roommate();

    // Parameterized Constructor: Initializes members with user-provided arguments
    Roommate(const std::string& name, const std::string& contact, const std::string& roomNumber);

    // Virtual destructor marked noexcept
    ~Roommate() noexcept override = default;

    // Getters (Accessors) - Marked const as they do not modify object state
    std::string getName() const;
    std::string getContact() const;
    std::string getRoomNumber() const;

    // Setters (Mutators) - Used to update attributes safely
    void setName(const std::string& name);
    void setContact(const std::string& contact);
    void setRoomNumber(const std::string& roomNumber);

    // Original display method preserved
    void displayDetails() const;

    // Overridden virtual functions enabling runtime polymorphism via TreatyRecord
    void displayRecord(std::ostream& os = std::cout) const override;
    std::string getSummaryLine() const override;

    // Output stream insertion operator (compile-time polymorphism)
    friend std::ostream& operator<<(std::ostream& os, const Roommate& roommate);
};

#endif // ROOMMATE_H
