#ifndef EXPENSE_H
#define EXPENSE_H

#include <string>
#include <iostream>
#include <iomanip>

#include "TreatyRecord.h"
#include "TreatyExceptions.h"

/**
 * @class Expense
 * @brief Represents a shared financial expense incurred by roommates.
 *
 * Mid-Semester OOP Principles Preserved:
 * - Encapsulation: Protects monetary values and descriptions using private access.
 * - Constructors: Provides both default and parameterized constructors.
 * - Operator Overloading: Binary '+' combines two Expense objects.
 *
 * Post-Mid-Semester Syllabus Extensions:
 * - Public Inheritance: Expense publicly inherits from TreatyRecord.
 * - Virtual Functions & Function Overriding: Overrides displayRecord() and getSummaryLine().
 * - Exception Handling: Throws InvalidExpenseException for negative amounts.
 * - Exception Specification (noexcept): getAmount() and destructor marked noexcept.
 * - Output Stream Overloading & Stream Manipulators: operator<< with fixed & setprecision(2).
 */
class Expense : public TreatyRecord {
private:
    std::string description;  // What the money was spent on (e.g., "Groceries", "Wi-Fi Bill")
    double amount;            // Cost of the expense in dollars/currency
    std::string paidBy;       // Name of the roommate who paid the bill

public:
    // Default Constructor: Safe fallback initialization
    Expense();

    // Parameterized Constructor (throws InvalidExpenseException if amount < 0.0)
    Expense(const std::string& description, double amount, const std::string& paidBy = "Shared");

    // Virtual destructor marked noexcept
    ~Expense() noexcept override = default;

    // Getters
    std::string getDescription() const;
    double getAmount() const noexcept;
    std::string getPaidBy() const;

    // Setters (setAmount throws InvalidExpenseException if amount < 0.0)
    void setDescription(const std::string& description);
    void setAmount(double amount);
    void setPaidBy(const std::string& paidBy);

    // Original display method preserved
    void displayExpenseDetails() const;

    // Overridden virtual functions (Runtime Polymorphism)
    void displayRecord(std::ostream& os = std::cout) const override;
    std::string getSummaryLine() const override;

    // Compile-time polymorphism: Overloaded binary '+' operator preserved
    Expense operator+(const Expense& other) const;

    // Output stream insertion operator (compile-time polymorphism)
    friend std::ostream& operator<<(std::ostream& os, const Expense& expense);
};

#endif // EXPENSE_H
