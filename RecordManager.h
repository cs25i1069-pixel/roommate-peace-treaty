#ifndef RECORD_MANAGER_H
#define RECORD_MANAGER_H

#include <vector>
#include <algorithm>
#include <iostream>
#include <sstream>
#include <utility>
#include <cstddef>

#include "TreatyRecord.h"
#include "TreatyExceptions.h"

/**
 * @file RecordManager.h
 * @brief Reusable class template for managing Roommate, Chore, and Expense collections.
 *
 * Syllabus Concepts Demonstrated:
 * - Protected Inheritance: RecordManagerBase : protected AuditBase
 * - Class Templates: RecordManager<T> shared across all three domain modules
 * - STL Containers & Iterators: std::vector<T> and iterator/const_iterator accessors
 * - STL Algorithms: std::count_if
 * - Exception Handling & Re-throwing: try/throw/catch and throw; on invalid selection
 * - noexcept: Non-throwing size/empty/audit getters
 */

// Protected Inheritance: AuditBase's public methods become protected inside RecordManagerBase,
// hiding them from external callers while allowing derived RecordManager<T> to use them.
class RecordManagerBase : protected AuditBase {
public:
    virtual ~RecordManagerBase() noexcept = default;
};

template <typename T>
class RecordManager : public RecordManagerBase {
private:
    std::vector<T> records;  // STL sequential container

public:
    using iterator = typename std::vector<T>::iterator;
    using const_iterator = typename std::vector<T>::const_iterator;

    // Add an existing object to the managed collection
    void addRecord(const T& item) {
        records.push_back(item);
        incrementRevision();  // Accessible via protected inheritance from AuditBase
    }

    // Construct an object in-place in the managed collection
    template <typename... Args>
    void emplaceRecord(Args&&... args) {
        records.emplace_back(std::forward<Args>(args)...);
        incrementRevision();
    }

    // Bounds-checked zero-based mutable access (throws InvalidSelectionException)
    T& getRecord(size_t index) {
        if (index >= records.size()) {
            std::ostringstream oss;
            oss << "Selection index " << (index + 1) << " is out of range (valid: 1 to "
                << records.size() << ").";
            throw InvalidSelectionException(oss.str());
        }
        return records[index];
    }

    // Bounds-checked zero-based const access
    const T& getRecord(size_t index) const {
        if (index >= records.size()) {
            std::ostringstream oss;
            oss << "Selection index " << (index + 1) << " is out of range (valid: 1 to "
                << records.size() << ").";
            throw InvalidSelectionException(oss.str());
        }
        return records[index];
    }

    // One-based user selection demonstrating explicit try, catch, and re-throw (throw;)
    T& selectByOneBasedIndex(int oneBasedIndex) {
        try {
            if (oneBasedIndex < 1) {
                std::ostringstream oss;
                oss << "Selection index " << oneBasedIndex << " must be at least 1.";
                throw InvalidSelectionException(oss.str());
            }
            return getRecord(static_cast<size_t>(oneBasedIndex - 1));
        } catch (const InvalidSelectionException&) {
            // Log context at manager layer and re-throw original exception to module handler
            std::cout << "  >> [RecordManager] Invalid record selection detected; re-throwing...\n";
            throw;
        }
    }

    const T& selectByOneBasedIndex(int oneBasedIndex) const {
        try {
            if (oneBasedIndex < 1) {
                std::ostringstream oss;
                oss << "Selection index " << oneBasedIndex << " must be at least 1.";
                throw InvalidSelectionException(oss.str());
            }
            return getRecord(static_cast<size_t>(oneBasedIndex - 1));
        } catch (const InvalidSelectionException&) {
            std::cout << "  >> [RecordManager] Invalid record selection detected; re-throwing...\n";
            throw;
        }
    }

    // Called when an existing record is modified in-place (e.g., Chore::markAsCompleted)
    void notifyRecordUpdated() noexcept {
        incrementRevision();
    }

    // Read-only exposure of protected AuditBase counter
    int getTotalChanges() const noexcept {
        return getRevisionCount();
    }

    size_t count() const noexcept {
        return records.size();
    }

    bool isEmpty() const noexcept {
        return records.empty();
    }

    // STL Iterator interface
    const_iterator cbegin() const noexcept { return records.cbegin(); }
    const_iterator cend() const noexcept { return records.cend(); }

    // STL Algorithm: std::count_if
    template <typename Predicate>
    size_t countMatching(Predicate pred) const {
        return static_cast<size_t>(std::count_if(records.cbegin(), records.cend(), pred));
    }
};

#endif // RECORD_MANAGER_H
