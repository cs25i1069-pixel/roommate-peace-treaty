#ifndef TREATY_EXCEPTIONS_H
#define TREATY_EXCEPTIONS_H

#include <stdexcept>
#include <string>

/**
 * @file TreatyExceptions.h
 * @brief Custom exception hierarchy for Roommate Peace Treaty.
 *
 * Syllabus Concepts Demonstrated:
 * - Exception Handling: Domain-specific exception classes derived from std::runtime_error.
 * - Public Inheritance: Derived exception types inherit what() from std::runtime_error.
 * - Exception Specifications (noexcept): Inherited what() const noexcept specification.
 */

// Base exception class for all Roommate Peace Treaty errors
class TreatyException : public std::runtime_error {
public:
    explicit TreatyException(const std::string& message)
        : std::runtime_error(message) {}
};

// Thrown when user stream input is malformed, empty, or out of valid menu range
class InvalidInputException : public TreatyException {
public:
    explicit InvalidInputException(const std::string& message)
        : TreatyException(message) {}
};

// Thrown when an expense has an invalid (e.g., negative or non-positive) monetary amount
class InvalidExpenseException : public TreatyException {
public:
    explicit InvalidExpenseException(const std::string& message)
        : TreatyException(message) {}
};

// Thrown when a user selects an out-of-range record index (e.g., Chore or Expense)
class InvalidSelectionException : public TreatyException {
public:
    explicit InvalidSelectionException(const std::string& message)
        : TreatyException(message) {}
};

#endif // TREATY_EXCEPTIONS_H
