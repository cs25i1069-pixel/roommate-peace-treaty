#ifndef CHORE_H
#define CHORE_H

#include <string>
#include <iostream>

#include "TreatyRecord.h"

/**
 * @class Chore
 * @brief Represents a household chore/task to maintain apartment peace.
 *
 * Mid-Semester OOP Principles Preserved:
 * - Encapsulation: Private state with public getters/setters.
 * - Default & Parameterized Constructors.
 *
 * Post-Mid-Semester Syllabus Extensions:
 * - Public Inheritance: Chore publicly inherits from TreatyRecord.
 * - Virtual Functions & Function Overriding: Overrides displayRecord() and getSummaryLine().
 * - Exception Specification (noexcept): Non-throwing status accessor, markAsCompleted(), and destructor.
 * - Output Stream Overloading: Overloaded operator<< for std::ostream output.
 */
class Chore : public TreatyRecord {
private:
    std::string taskDescription;  // What needs to be done (e.g., "Take out trash")
    bool isCompleted;             // Status flag: false = pending, true = done
    std::string assignedRoommate; // Name of the roommate responsible

public:
    // Default Constructor
    Chore();

    // Parameterized Constructor
    Chore(const std::string& description, const std::string& assignedTo = "Unassigned", bool status = false);

    // Virtual destructor marked noexcept
    ~Chore() noexcept override = default;

    // Getters
    std::string getDescription() const;
    bool getStatus() const noexcept;
    std::string getAssignedRoommate() const;

    // Setters
    void setDescription(const std::string& description);
    void setStatus(bool status) noexcept;
    void setAssignedRoommate(const std::string& assignedTo);

    // Member function to transition status to completed (non-throwing)
    void markAsCompleted() noexcept;

    // Original display method preserved
    void displayChoreStatus() const;

    // Overridden virtual functions (Runtime Polymorphism)
    void displayRecord(std::ostream& os = std::cout) const override;
    std::string getSummaryLine() const override;

    // Output stream insertion operator (compile-time polymorphism)
    friend std::ostream& operator<<(std::ostream& os, const Chore& chore);
};

#endif // CHORE_H
