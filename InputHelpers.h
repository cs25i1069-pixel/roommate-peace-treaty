#ifndef INPUT_HELPERS_H
#define INPUT_HELPERS_H

#include <iostream>
#include <iomanip>
#include <sstream>
#include <string>
#include <algorithm>

#include "TreatyRecord.h"
#include "TreatyExceptions.h"
#include "RecordManager.h"

/**
 * @file InputHelpers.h
 * @brief Stream input validation, formatting, and polymorphic display helpers.
 *
 * Syllabus Concepts Demonstrated:
 * - Private Inheritance: ValidatedInputHelper : private StreamStateHelper
 * - Function Templates: Generic numeric input reading and record selection/display templates
 * - Input/Output Streams & State Handling: std::cin/std::cout, fail(), clear(), good(), eof()
 * - Stream Manipulators: setw(), setfill()
 * - Exception Handling & Re-throwing: try/throw/catch and throw;
 * - Runtime Polymorphism: displayPolymorphicRecord(const TreatyRecord&, ...)
 * - STL Algorithm & Iterators: std::for_each over cbegin()..cend()
 */

// Private Inheritance ("implemented-in-terms-of" StreamStateHelper):
// Low-level stream state methods remain private inside ValidatedInputHelper.
class ValidatedInputHelper : private StreamStateHelper {
public:
    // Function template to read any stream-extractable numeric type (int, double, etc.)
    template <typename T>
    T readStreamNumber(const std::string& prompt) const {
        T value{};
        while (true) {
            std::cout << prompt;
            try {
                if (isStreamEof(std::cin)) {
                    throw InvalidInputException("End of input stream reached.");
                }

                std::cin >> value;

                if (isStreamFail(std::cin)) {
                    if (isStreamEof(std::cin)) {
                        throw InvalidInputException("Input stream closed before value was entered.");
                    }
                    resetInputStream(std::cin);
                    throw InvalidInputException("Invalid numeric input. Please enter a valid number.");
                }

                if (isStreamGood(std::cin)) {
                    flushLineRemainder(std::cin);
                } else if (isStreamEof(std::cin)) {
                    // Valid token read right at EOF; clear eofbit so valid value is returned
                    std::cin.clear();
                }

                return value;
            } catch (const InvalidInputException& ex) {
                if (isStreamEof(std::cin)) {
                    // Re-throw EOF so caller can terminate gracefully without infinite looping
                    throw;
                }
                std::cout << "  >> [Error] " << ex.what() << "\n";
            }
        }
    }

    // Function template for bounded numeric input [minVal, maxVal]
    template <typename T>
    T readBoundedNumber(T minVal, T maxVal, const std::string& prompt) const {
        while (true) {
            try {
                T value = readStreamNumber<T>(prompt);
                if (value < minVal || value > maxVal) {
                    std::ostringstream oss;
                    oss << "Value must be between " << minVal << " and " << maxVal << ".";
                    throw InvalidInputException(oss.str());
                }
                return value;
            } catch (const InvalidInputException& ex) {
                if (isStreamEof(std::cin)) {
                    throw;
                }
                std::cout << "  >> [Error] " << ex.what() << "\n";
            }
        }
    }

    // Non-empty trimmed string reader using std::getline and stream state checks
    std::string readNonEmptyString(const std::string& prompt) const {
        std::string input;
        while (true) {
            std::cout << prompt;
            try {
                if (isStreamEof(std::cin)) {
                    throw InvalidInputException("End of input stream reached.");
                }
                std::getline(std::cin, input);
                if (isStreamFail(std::cin)) {
                    if (isStreamEof(std::cin)) {
                        throw InvalidInputException("Input stream closed unexpectedly.");
                    }
                    resetInputStream(std::cin);
                    throw InvalidInputException("Stream read error occurred.");
                }

                size_t start = input.find_first_not_of(" \t\r\n");
                if (start == std::string::npos) {
                    throw InvalidInputException("Input cannot be empty. Please enter valid text.");
                }
                size_t end = input.find_last_not_of(" \t\r\n");
                return input.substr(start, end - start + 1);
            } catch (const InvalidInputException& ex) {
                if (isStreamEof(std::cin)) {
                    throw;
                }
                std::cout << "  >> [Error] " << ex.what() << "\n";
            }
        }
    }
};

// Shared helper instance used by input wrappers
inline const ValidatedInputHelper& inputHelper() noexcept {
    static const ValidatedInputHelper helper;
    return helper;
}

// Function Template: reusable bounded input validation
template <typename T>
T getValidatedRange(T minVal, T maxVal, const std::string& prompt) {
    return inputHelper().readBoundedNumber<T>(minVal, maxVal, prompt);
}

// Function Template: reads a numeric value allowing caller to handle domain exceptions
template <typename T>
T readRawNumericInput(const std::string& prompt) {
    return inputHelper().readStreamNumber<T>(prompt);
}

// Preserved input validation wrappers
inline std::string getValidString(const std::string& prompt) {
    return inputHelper().readNonEmptyString(prompt);
}

inline int getValidInt(int minVal, int maxVal, const std::string& prompt = "Select an option: ") {
    return getValidatedRange<int>(minVal, maxVal, prompt);
}

// Polymorphic display of any TreatyRecord-derived object via base-class reference
// Demonstrates Runtime Polymorphism + Stream Manipulators (setw, setfill)
inline void displayPolymorphicRecord(const TreatyRecord& record, int oneBasedIndex, std::ostream& os = std::cout) {
    os << record.getCategoryLabel() << " #"
       << std::right << std::setw(2) << std::setfill('0') << oneBasedIndex
       << std::setfill(' ') << std::left << ":\n";
    record.displayRecord(os);  // Virtual function call resolved dynamically at runtime
}

// Function Template: reusable display of any RecordManager<T> collection via base reference + std::for_each
template <typename T>
void displayManagedRecords(const RecordManager<T>& manager, std::ostream& os = std::cout) {
    int index = 1;
    std::for_each(manager.cbegin(), manager.cend(), [&index, &os](const T& item) {
        // Upcast to const TreatyRecord& for runtime polymorphism
        const TreatyRecord& polyRecord = item;
        displayPolymorphicRecord(polyRecord, index++, os);
        os << std::setw(42) << std::setfill('-') << "" << std::setfill(' ') << "\n";
    });
}

// Function Template: bounds-checked mutable selection with exception re-throwing
template <typename T>
T& selectRecordInteractive(RecordManager<T>& manager, const std::string& prompt, int& outOneBasedIdx) {
    while (true) {
        try {
            int idx = readRawNumericInput<int>(prompt);
            T& record = manager.selectByOneBasedIndex(idx);
            outOneBasedIdx = idx;
            return record;
        } catch (const InvalidSelectionException& ex) {
            std::cout << "  >> [Error] " << ex.what() << "\n";
        }
    }
}

// Function Template: bounds-checked const selection with exception re-throwing
template <typename T>
const T& selectConstRecordInteractive(const RecordManager<T>& manager, const std::string& prompt, int& outOneBasedIdx) {
    while (true) {
        try {
            int idx = readRawNumericInput<int>(prompt);
            const T& record = manager.selectByOneBasedIndex(idx);
            outOneBasedIdx = idx;
            return record;
        } catch (const InvalidSelectionException& ex) {
            std::cout << "  >> [Error] " << ex.what() << "\n";
        }
    }
}

#endif // INPUT_HELPERS_H
