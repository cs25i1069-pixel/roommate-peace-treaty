#ifndef TREATY_RECORD_H
#define TREATY_RECORD_H

#include <string>
#include <iostream>
#include <iomanip>
#include <limits>

/**
 * @file TreatyRecord.h
 * @brief Base classes demonstrating Public, Protected, and Private Inheritance foundations,
 *        Virtual Functions, Runtime Polymorphism, Stream Formatting, and noexcept.
 */

/**
 * @class TreatyRecord
 * @brief Abstract base class for Roommate, Chore, and Expense (Public Inheritance base).
 *
 * Syllabus Concepts Demonstrated:
 * - Virtual Functions & Abstract Interface: Pure virtual methods displayRecord() and getSummaryLine().
 * - Runtime Polymorphism: Enables uniform display of Roommate, Chore, and Expense via base reference/pointer.
 * - noexcept: Non-throwing virtual destructor and category getter.
 */
class TreatyRecord {
protected:
    std::string categoryLabel;  // Protected member accessible to derived domain classes

    // Protected stream formatting helper using setw() and setfill()
    void printFormattedField(std::ostream& os, const std::string& label, const std::string& value) const;

public:
    explicit TreatyRecord(const std::string& category = "Record");
    virtual ~TreatyRecord() noexcept = default;

    // Non-throwing accessor marked noexcept
    const std::string& getCategoryLabel() const noexcept;

    // Pure virtual functions overridden by Roommate, Chore, and Expense
    virtual void displayRecord(std::ostream& os = std::cout) const = 0;
    virtual std::string getSummaryLine() const = 0;
};

/**
 * @class AuditBase
 * @brief Tracks modification counts for managed collections (Protected Inheritance base).
 *
 * Syllabus Concepts Demonstrated:
 * - Protected Inheritance: RecordManagerBase inherits protectedly from AuditBase so external
 *   callers cannot mutate revision counts directly, while derived RecordManager<T> still can.
 * - noexcept: All counter operations are guaranteed not to throw.
 */
class AuditBase {
private:
    int revisionCount;

public:
    AuditBase() noexcept;
    virtual ~AuditBase() noexcept = default;

    void incrementRevision() noexcept;
    int getRevisionCount() const noexcept;
};

/**
 * @class StreamStateHelper
 * @brief Low-level input stream state inspection & recovery utilities (Private Inheritance base).
 *
 * Syllabus Concepts Demonstrated:
 * - Private Inheritance: ValidatedInputHelper inherits privately from StreamStateHelper
 *   ("implemented-in-terms-of"), keeping stream-recovery primitives internal.
 * - Stream State Handling: Uses good(), fail(), eof(), and clear().
 */
class StreamStateHelper {
public:
    virtual ~StreamStateHelper() noexcept = default;

    bool isStreamGood(const std::istream& in) const noexcept;
    bool isStreamFail(const std::istream& in) const noexcept;
    bool isStreamEof(const std::istream& in) const noexcept;
    void resetInputStream(std::istream& in) const;
    void flushLineRemainder(std::istream& in) const;
};

#endif // TREATY_RECORD_H
