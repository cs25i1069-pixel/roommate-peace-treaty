/**
 * ============================================================================
 * Project Title : Roommate Peace Treaty - Household OOP Manager (Standalone Edition)
 * Course        : Object-Oriented Programming (OOP)
 * Language      : C++17
 *
 * Note: This standalone single-file version mirrors the multi-file project for
 * single-file submissions while preserving all mid-semester and post-mid-semester
 * OOP syllabus concepts.
 *
 * Mid-Semester OOP Concepts Preserved:
 *  1. Encapsulation: Private members with public getters/setters.
 *  2. Constructors: Default and parameterized constructors across all classes.
 *  3. Operator Overloading: Overloaded binary '+' operator in Expense.
 *
 * Post-Mid-Semester OOP Concepts Integrated:
 *  1. Public, Private & Protected Inheritance.
 *  2. Runtime & Compile-Time Polymorphism.
 *  3. Virtual Functions & Function Overriding.
 *  4. Function Templates & RecordManager<T> Class Template.
 *  5. Streams, Stream State Handling (fail, clear, good, eof) & Manipulators (setw, setprecision, fixed, setfill).
 *  6. Exception Handling (try, throw, catch), Re-throwing (throw;), and noexcept.
 *  7. STL Containers (std::vector), Iterators (cbegin/cend), & Algorithms (std::for_each, std::count_if, std::accumulate).
 * ============================================================================
 */

#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
#include <sstream>
#include <limits>
#include <stdexcept>
#include <algorithm>
#include <numeric>
#include <utility>
#include <cstddef>

// ============================================================================
// CUSTOM EXCEPTION HIERARCHY
// ============================================================================
class TreatyException : public std::runtime_error {
public:
    explicit TreatyException(const std::string& message)
        : std::runtime_error(message) {}
};

class InvalidInputException : public TreatyException {
public:
    explicit InvalidInputException(const std::string& message)
        : TreatyException(message) {}
};

class InvalidExpenseException : public TreatyException {
public:
    explicit InvalidExpenseException(const std::string& message)
        : TreatyException(message) {}
};

class InvalidSelectionException : public TreatyException {
public:
    explicit InvalidSelectionException(const std::string& message)
        : TreatyException(message) {}
};

// ============================================================================
// BASE CLASSES (Public, Protected, Private Inheritance Foundations)
// ============================================================================

// Abstract Base Class for Public Inheritance + Virtual Functions + Runtime Polymorphism
class TreatyRecord {
protected:
    std::string categoryLabel;

    void printFormattedField(std::ostream& os, const std::string& label, const std::string& value) const {
        os << "  " << std::left << std::setw(12) << std::setfill(' ') << label
           << ": " << value << "\n";
    }

public:
    explicit TreatyRecord(const std::string& category = "Record")
        : categoryLabel(category) {}
    virtual ~TreatyRecord() noexcept = default;

    const std::string& getCategoryLabel() const noexcept { return categoryLabel; }

    virtual void displayRecord(std::ostream& os = std::cout) const = 0;
    virtual std::string getSummaryLine() const = 0;
};

// Base Class for Protected Inheritance
class AuditBase {
private:
    int revisionCount;

public:
    AuditBase() noexcept : revisionCount(0) {}
    virtual ~AuditBase() noexcept = default;

    void incrementRevision() noexcept { ++revisionCount; }
    int getRevisionCount() const noexcept { return revisionCount; }
};

// Base Class for Private Inheritance (Stream State Handling: good, fail, eof, clear)
class StreamStateHelper {
public:
    virtual ~StreamStateHelper() noexcept = default;

    bool isStreamGood(const std::istream& in) const noexcept { return in.good(); }
    bool isStreamFail(const std::istream& in) const noexcept { return in.fail(); }
    bool isStreamEof(const std::istream& in) const noexcept { return in.eof(); }

    void resetInputStream(std::istream& in) const {
        in.clear();
        in.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }

    void flushLineRemainder(std::istream& in) const {
        if (in.good()) {
            in.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
    }
};

// ============================================================================
// CLASS 1: ROOMMATE (Public Inheritance from TreatyRecord)
// ============================================================================
class Roommate : public TreatyRecord {
private:
    std::string name;
    std::string contact;
    std::string roomNumber;

public:
    Roommate()
        : TreatyRecord("Roommate"), name("Unknown"), contact("N/A"), roomNumber("Unassigned") {}

    Roommate(const std::string& name, const std::string& contact, const std::string& roomNumber)
        : TreatyRecord("Roommate"), name(name), contact(contact), roomNumber(roomNumber) {}

    ~Roommate() noexcept override = default;

    std::string getName() const { return name; }
    std::string getContact() const { return contact; }
    std::string getRoomNumber() const { return roomNumber; }

    void setName(const std::string& name) { this->name = name; }
    void setContact(const std::string& contact) { this->contact = contact; }
    void setRoomNumber(const std::string& roomNumber) { this->roomNumber = roomNumber; }

    void displayDetails() const { displayRecord(std::cout); }

    void displayRecord(std::ostream& os = std::cout) const override {
        printFormattedField(os, "Name", name);
        printFormattedField(os, "Contact", contact);
        printFormattedField(os, "Room / Bed", roomNumber);
    }

    std::string getSummaryLine() const override {
        std::ostringstream oss;
        oss << name << " (" << roomNumber << ")";
        return oss.str();
    }

    friend std::ostream& operator<<(std::ostream& os, const Roommate& roommate) {
        roommate.displayRecord(os);
        return os;
    }
};

// ============================================================================
// CLASS 2: CHORE (Public Inheritance from TreatyRecord)
// ============================================================================
class Chore : public TreatyRecord {
private:
    std::string taskDescription;
    bool isCompleted;
    std::string assignedRoommate;

public:
    Chore()
        : TreatyRecord("Chore"), taskDescription("General Cleaning"), isCompleted(false), assignedRoommate("Unassigned") {}

    Chore(const std::string& description, const std::string& assignedTo = "Unassigned", bool status = false)
        : TreatyRecord("Chore"), taskDescription(description), isCompleted(status), assignedRoommate(assignedTo) {}

    ~Chore() noexcept override = default;

    std::string getDescription() const { return taskDescription; }
    bool getStatus() const noexcept { return isCompleted; }
    std::string getAssignedRoommate() const { return assignedRoommate; }

    void setDescription(const std::string& description) { this->taskDescription = description; }
    void setStatus(bool status) noexcept { this->isCompleted = status; }
    void setAssignedRoommate(const std::string& assignedTo) { this->assignedRoommate = assignedTo; }

    void markAsCompleted() noexcept { isCompleted = true; }

    void displayChoreStatus() const { displayRecord(std::cout); }

    void displayRecord(std::ostream& os = std::cout) const override {
        std::string statusTag = isCompleted ? "[COMPLETED]" : "[ PENDING ]";
        printFormattedField(os, "Status", statusTag);
        printFormattedField(os, "Task", taskDescription);
        printFormattedField(os, "Assigned", assignedRoommate);
    }

    std::string getSummaryLine() const override {
        std::ostringstream oss;
        oss << (isCompleted ? "[COMPLETED] " : "[ PENDING ] ")
            << taskDescription << " (" << assignedRoommate << ")";
        return oss.str();
    }

    friend std::ostream& operator<<(std::ostream& os, const Chore& chore) {
        chore.displayRecord(os);
        return os;
    }
};

// ============================================================================
// CLASS 3: EXPENSE (Public Inheritance from TreatyRecord)
// ============================================================================
class Expense : public TreatyRecord {
private:
    std::string description;
    double amount;
    std::string paidBy;

public:
    Expense()
        : TreatyRecord("Expense"), description("General Expense"), amount(0.0), paidBy("Shared") {}

    Expense(const std::string& description, double amount, const std::string& paidBy = "Shared")
        : TreatyRecord("Expense"), description(description), amount(0.0), paidBy(paidBy) {
        setAmount(amount);
    }

    ~Expense() noexcept override = default;

    std::string getDescription() const { return description; }
    double getAmount() const noexcept { return amount; }
    std::string getPaidBy() const { return paidBy; }

    void setDescription(const std::string& description) { this->description = description; }

    void setAmount(double amount) {
        if (amount < 0.0) {
            throw InvalidExpenseException("Expense amount cannot be negative.");
        }
        this->amount = amount;
    }

    void setPaidBy(const std::string& paidBy) { this->paidBy = paidBy; }

    void displayExpenseDetails() const { displayRecord(std::cout); }

    void displayRecord(std::ostream& os = std::cout) const override {
        std::ostringstream amtStream;
        amtStream << "$" << std::fixed << std::setprecision(2) << amount;

        printFormattedField(os, "Item / Desc", description);
        printFormattedField(os, "Amount", amtStream.str());
        printFormattedField(os, "Paid By", paidBy);
    }

    std::string getSummaryLine() const override {
        std::ostringstream oss;
        oss << description << " - $" << std::fixed << std::setprecision(2) << amount
            << " (Paid by " << paidBy << ")";
        return oss.str();
    }

    Expense operator+(const Expense& other) const {
        std::string combinedDesc = this->description + " + " + other.description;
        double totalAmount = this->amount + other.amount;
        std::string combinedPayer = (this->paidBy == other.paidBy)
            ? this->paidBy
            : (this->paidBy + " & " + other.paidBy);
        return Expense(combinedDesc, totalAmount, combinedPayer);
    }

    friend std::ostream& operator<<(std::ostream& os, const Expense& expense) {
        expense.displayRecord(os);
        return os;
    }
};

// ============================================================================
// CLASS TEMPLATE: RecordManager<T> (with Protected Inheritance from AuditBase)
// ============================================================================
class RecordManagerBase : protected AuditBase {
public:
    virtual ~RecordManagerBase() noexcept = default;
};

template <typename T>
class RecordManager : public RecordManagerBase {
private:
    std::vector<T> records;

public:
    using iterator = typename std::vector<T>::iterator;
    using const_iterator = typename std::vector<T>::const_iterator;

    void addRecord(const T& item) {
        records.push_back(item);
        incrementRevision();
    }

    template <typename... Args>
    void emplaceRecord(Args&&... args) {
        records.emplace_back(std::forward<Args>(args)...);
        incrementRevision();
    }

    T& getRecord(size_t index) {
        if (index >= records.size()) {
            std::ostringstream oss;
            oss << "Selection index " << (index + 1) << " is out of range (valid: 1 to "
                << records.size() << ").";
            throw InvalidSelectionException(oss.str());
        }
        return records[index];
    }

    const T& getRecord(size_t index) const {
        if (index >= records.size()) {
            std::ostringstream oss;
            oss << "Selection index " << (index + 1) << " is out of range (valid: 1 to "
                << records.size() << ").";
            throw InvalidSelectionException(oss.str());
        }
        return records[index];
    }

    T& selectByOneBasedIndex(int oneBasedIndex) {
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

    void notifyRecordUpdated() noexcept { incrementRevision(); }
    int getTotalChanges() const noexcept { return getRevisionCount(); }
    size_t count() const noexcept { return records.size(); }
    bool isEmpty() const noexcept { return records.empty(); }

    const_iterator cbegin() const noexcept { return records.cbegin(); }
    const_iterator cend() const noexcept { return records.cend(); }

    template <typename Predicate>
    size_t countMatching(Predicate pred) const {
        return static_cast<size_t>(std::count_if(records.cbegin(), records.cend(), pred));
    }
};

// ============================================================================
// STREAM INPUT HELPER (Private Inheritance from StreamStateHelper)
// ============================================================================
class ValidatedInputHelper : private StreamStateHelper {
public:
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
                    std::cin.clear();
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

inline const ValidatedInputHelper& inputHelper() noexcept {
    static const ValidatedInputHelper helper;
    return helper;
}

template <typename T>
T getValidatedRange(T minVal, T maxVal, const std::string& prompt) {
    return inputHelper().readBoundedNumber<T>(minVal, maxVal, prompt);
}

template <typename T>
T readRawNumericInput(const std::string& prompt) {
    return inputHelper().readStreamNumber<T>(prompt);
}

inline std::string getValidString(const std::string& prompt) {
    return inputHelper().readNonEmptyString(prompt);
}

inline int getValidInt(int minVal, int maxVal, const std::string& prompt = "Select an option: ") {
    return getValidatedRange<int>(minVal, maxVal, prompt);
}

inline void displayPolymorphicRecord(const TreatyRecord& record, int oneBasedIndex, std::ostream& os = std::cout) {
    os << record.getCategoryLabel() << " #"
       << std::right << std::setw(2) << std::setfill('0') << oneBasedIndex
       << std::setfill(' ') << std::left << ":\n";
    record.displayRecord(os);
}

template <typename T>
void displayManagedRecords(const RecordManager<T>& manager, std::ostream& os = std::cout) {
    int index = 1;
    std::for_each(manager.cbegin(), manager.cend(), [&index, &os](const T& item) {
        const TreatyRecord& polyRecord = item;
        displayPolymorphicRecord(polyRecord, index++, os);
        os << std::setw(42) << std::setfill('-') << "" << std::setfill(' ') << "\n";
    });
}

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

// ============================================================================
// UI & VALIDATION HELPERS
// ============================================================================
void printDivider(char ch = '=', int length = 68) {
    std::cout << std::setfill(ch) << std::setw(length) << "" << std::setfill(' ') << "\n";
}

void printHeader(const std::string& title) {
    printDivider('=');
    std::cout << "   " << title << "\n";
    printDivider('=');
}

Expense createValidatedExpense(const std::string& description, double amount, const std::string& payer) {
    try {
        if (amount <= 0.0) {
            throw InvalidExpenseException("Expense amount must be greater than $0.00.");
        }
        return Expense(description, amount, payer);
    } catch (const InvalidExpenseException&) {
        std::cout << "  >> [Expense Validation] Invalid amount rejected; re-throwing to module...\n";
        throw;
    }
}

// ============================================================================
// MODULE 1: ROOMMATES MANAGEMENT
// ============================================================================
void viewAllRoommates(const RecordManager<Roommate>& roommates) {
    std::cout << "\n--- CURRENT REGISTERED ROOMMATES (" << roommates.count()
              << " | Revisions: " << roommates.getTotalChanges() << ") ---\n";
    if (roommates.isEmpty()) {
        std::cout << "  No roommates registered yet.\n";
        return;
    }
    displayManagedRecords(roommates);
}

void manageRoommatesMenu(RecordManager<Roommate>& roommates) {
    while (true) {
        std::cout << "\n========================================\n";
        std::cout << "       MODULE 1: ROOMMATES DIRECTORY     \n";
        std::cout << "========================================\n";
        std::cout << "1. View All Roommates\n";
        std::cout << "2. Add a New Roommate (Parameterized Constructor)\n";
        std::cout << "3. Add a Default Roommate (Default Constructor Demo)\n";
        std::cout << "4. Return to Main Menu\n";
        std::cout << "----------------------------------------\n";

        int choice = getValidInt(1, 4);

        if (choice == 1) {
            viewAllRoommates(roommates);
        } else if (choice == 2) {
            std::cout << "\n--- Add New Roommate ---\n";
            std::string name = getValidString("Enter roommate name: ");
            std::string contact = getValidString("Enter phone or email: ");
            std::string room = getValidString("Enter bedroom/room ID: ");

            Roommate newRoommate(name, contact, room);
            roommates.addRecord(newRoommate);
            const TreatyRecord& polyRef = newRoommate;
            std::cout << ">> Success: Roommate \"" << polyRef.getSummaryLine()
                      << "\" added to the treaty records!\n";
        } else if (choice == 3) {
            std::cout << "\n--- Adding Roommate via Default Constructor ---\n";
            Roommate blankRoommate;
            std::cout << "Created default instance with initial values:\n";
            std::cout << blankRoommate;

            std::cout << "Now populating values using public Setters (Encapsulation)...\n";
            std::string name = getValidString("Enter roommate name: ");
            std::string contact = getValidString("Enter phone or email: ");
            std::string room = getValidString("Enter bedroom/room ID: ");

            blankRoommate.setName(name);
            blankRoommate.setContact(contact);
            blankRoommate.setRoomNumber(room);

            roommates.addRecord(blankRoommate);
            std::cout << ">> Success: Roommate \"" << name << "\" configured and saved!\n";
        } else {
            break;
        }
    }
}

// ============================================================================
// MODULE 2: CHORES TRACKER
// ============================================================================
void viewAllChores(const RecordManager<Chore>& chores) {
    size_t completedCount = chores.countMatching([](const Chore& c) {
        return c.getStatus();
    });
    size_t pendingCount = chores.count() - completedCount;

    std::cout << "\n--- HOUSEHOLD CHORES STATUS BOARD (" << chores.count()
              << " | Completed: " << completedCount
              << " | Pending: " << pendingCount << ") ---\n";
    if (chores.isEmpty()) {
        std::cout << "  No chores recorded yet. The apartment is spotless!\n";
        return;
    }
    displayManagedRecords(chores);
}

void manageChoresMenu(RecordManager<Chore>& chores, const RecordManager<Roommate>& roommates) {
    while (true) {
        std::cout << "\n========================================\n";
        std::cout << "       MODULE 2: HOUSEHOLD CHORES BOARD  \n";
        std::cout << "========================================\n";
        std::cout << "1. View All Chores\n";
        std::cout << "2. Add a New Chore\n";
        std::cout << "3. Mark a Chore as Completed\n";
        std::cout << "4. Return to Main Menu\n";
        std::cout << "----------------------------------------\n";

        int choice = getValidInt(1, 4);

        if (choice == 1) {
            viewAllChores(chores);
        } else if (choice == 2) {
            std::cout << "\n--- Add New Household Chore ---\n";
            std::string desc = getValidString("Enter chore description (e.g., Wash dishes): ");

            std::string assignee = "Unassigned";
            if (!roommates.isEmpty()) {
                std::cout << "\nAssign this task to:\n";
                std::cout << "0. Leave Unassigned\n";
                for (size_t i = 0; i < roommates.count(); ++i) {
                    std::cout << (i + 1) << ". " << roommates.getRecord(i).getName() << "\n";
                }
                int assignChoice = getValidInt(0, static_cast<int>(roommates.count()));
                if (assignChoice > 0) {
                    assignee = roommates.getRecord(static_cast<size_t>(assignChoice - 1)).getName();
                }
            } else {
                assignee = getValidString("Enter person responsible (or 'Unassigned'): ");
            }

            Chore newChore(desc, assignee, false);
            chores.addRecord(newChore);
            const TreatyRecord& polyRef = newChore;
            std::cout << ">> Success: Chore recorded (" << polyRef.getSummaryLine() << ")!\n";
        } else if (choice == 3) {
            if (chores.isEmpty()) {
                std::cout << ">> No chores available to update.\n";
                continue;
            }
            viewAllChores(chores);
            int choreIdx = 0;
            std::string prompt = "Select chore index to mark as COMPLETED (1 to "
                               + std::to_string(chores.count()) + "): ";
            Chore& selectedChore = selectRecordInteractive(chores, prompt, choreIdx);
            selectedChore.markAsCompleted();
            chores.notifyRecordUpdated();
            std::cout << ">> Great job! Chore #" << choreIdx << " is now marked as [COMPLETED]!\n";
        } else {
            break;
        }
    }
}

// ============================================================================
// MODULE 3: EXPENSES LEDGER
// ============================================================================
void viewAllExpenses(const RecordManager<Expense>& expenses) {
    std::cout << "\n--- SHARED EXPENSES LEDGER (" << expenses.count() << ") ---\n";
    if (expenses.isEmpty()) {
        std::cout << "  No expenses logged yet.\n";
        return;
    }
    displayManagedRecords(expenses);

    double grandTotal = std::accumulate(
        expenses.cbegin(), expenses.cend(), 0.0,
        [](double runningSum, const Expense& exp) {
            return runningSum + exp.getAmount();
        }
    );

    std::cout << ">>> TOTAL HOUSEHOLD EXPENDITURE: $"
              << std::fixed << std::setprecision(2) << grandTotal << "\n";
}

void manageExpensesMenu(RecordManager<Expense>& expenses, const RecordManager<Roommate>& roommates) {
    while (true) {
        std::cout << "\n========================================\n";
        std::cout << "       MODULE 3: SHARED EXPENSES LEDGER  \n";
        std::cout << "========================================\n";
        std::cout << "1. View All Recorded Expenses\n";
        std::cout << "2. Record a New Expense\n";
        std::cout << "3. Return to Main Menu\n";
        std::cout << "----------------------------------------\n";

        int choice = getValidInt(1, 3);

        if (choice == 1) {
            viewAllExpenses(expenses);
        } else if (choice == 2) {
            std::cout << "\n--- Record New Shared Expense ---\n";
            std::string desc = getValidString("Enter expense description (e.g., Internet bill): ");

            Expense newExpense;
            while (true) {
                try {
                    double amt = readRawNumericInput<double>("Enter amount ($): ");
                    newExpense = createValidatedExpense(desc, amt, "Shared");
                    break;
                } catch (const InvalidExpenseException& ex) {
                    std::cout << "  >> [Error] " << ex.what() << "\n";
                }
            }

            std::string payer = "Shared";
            if (!roommates.isEmpty()) {
                std::cout << "\nWho paid for this?\n";
                std::cout << "0. Shared / Split Equally\n";
                for (size_t i = 0; i < roommates.count(); ++i) {
                    std::cout << (i + 1) << ". " << roommates.getRecord(i).getName() << "\n";
                }
                int payerChoice = getValidInt(0, static_cast<int>(roommates.count()));
                if (payerChoice > 0) {
                    payer = roommates.getRecord(static_cast<size_t>(payerChoice - 1)).getName();
                }
            } else {
                payer = getValidString("Enter who paid (e.g., Alice, Bob): ");
            }

            newExpense.setPaidBy(payer);
            expenses.addRecord(newExpense);
            std::cout << ">> Success: Expense of $" << std::fixed << std::setprecision(2)
                      << newExpense.getAmount() << " recorded!\n";
        } else {
            break;
        }
    }
}

// ============================================================================
// MODULE 4: OPERATOR OVERLOADING DEMONSTRATION
// ============================================================================
void demonstrateOperatorOverloading(RecordManager<Expense>& expenses) {
    printHeader("MODULE 4: OPERATOR OVERLOADING (Expense + Expense)");
    std::cout << "In C++, operator overloading provides a clean syntax to define custom\n"
              << "behaviors for standard operators when applied to user-defined objects.\n\n"
              << "Here, we overload the binary '+' operator on the Expense class:\n"
              << "    Expense combinedExpense = expenseA + expenseB;\n"
              << "This computes: combinedAmount = amtA + amtB, and combines the descriptions!\n\n";

    auto readExpenseEntry = [](int labelIndex) -> Expense {
        std::string desc = getValidString("Enter description for Expense #" + std::to_string(labelIndex) + ": ");
        Expense exp;
        while (true) {
            try {
                double amt = readRawNumericInput<double>("Enter amount for Expense #" + std::to_string(labelIndex) + ": $");
                exp = createValidatedExpense(desc, amt, "Shared");
                break;
            } catch (const InvalidExpenseException& ex) {
                std::cout << "  >> [Error] " << ex.what() << "\n";
            }
        }
        std::string payer = getValidString("Enter payer for Expense #" + std::to_string(labelIndex) + ": ");
        exp.setPaidBy(payer);
        return exp;
    };

    if (expenses.count() < 2) {
        std::cout << "[Note] You currently have " << expenses.count()
                  << " expense(s) logged. We need at least 2 expenses.\n";
        std::cout << "Would you like to enter two custom expenses to test right now? (1 = Yes, 2 = Back): ";
        int opt = getValidInt(1, 2);
        if (opt == 2) return;

        Expense exp1 = readExpenseEntry(1);
        Expense exp2 = readExpenseEntry(2);

        std::cout << "\n--- EXECUTING OVERLOADED '+' OPERATOR ---\n";
        Expense result = exp1 + exp2;

        std::cout << "\n[Operand 1]\n" << exp1;
        std::cout << "\n[Operand 2]\n" << exp2;
        std::cout << "\n[Resulting Combined Object: (exp1 + exp2)]\n" << result;

        std::cout << "\nSave this combined result into the active ledger? (1 = Yes, 2 = No): ";
        if (getValidInt(1, 2) == 1) {
            expenses.addRecord(result);
            std::cout << ">> Saved to ledger!\n";
        }
        return;
    }

    viewAllExpenses(expenses);

    int idx1 = 0;
    int idx2 = 0;
    std::string prompt1 = "\nSelect the index of the FIRST expense to add (1 to " + std::to_string(expenses.count()) + "): ";
    const Expense& expA = selectConstRecordInteractive(expenses, prompt1, idx1);

    std::string prompt2 = "Select the index of the SECOND expense to add (1 to " + std::to_string(expenses.count()) + "): ";
    const Expense& expB = selectConstRecordInteractive(expenses, prompt2, idx2);

    printDivider('-', 55);
    std::cout << ">>> EXECUTING C++ CODE: Expense combined = expenses["
              << idx1 << "] + expenses[" << idx2 << "];\n";
    printDivider('-', 55);

    Expense combined = expA + expB;

    std::cout << "\n[Left Operand / Expense #" << idx1 << "]:\n";
    expA.displayExpenseDetails();

    std::cout << "\n[Right Operand / Expense #" << idx2 << "]:\n";
    expB.displayExpenseDetails();

    std::cout << "\n[Combined Output / Resulting Expense Object]:\n";
    const TreatyRecord& combinedPoly = combined;
    combinedPoly.displayRecord(std::cout);
    std::cout << "  Summary     : " << combinedPoly.getSummaryLine() << "\n";
    printDivider('-', 55);

    std::cout << "\nWould you like to save this combined expense into the ledger? (1 = Yes, 2 = No): ";
    if (getValidInt(1, 2) == 1) {
        expenses.addRecord(combined);
        std::cout << ">> Success: Combined expense added to shared records as Expense #"
                  << expenses.count() << "!\n";
    }
}

// ============================================================================
// SAMPLE DATA SEEDER
// ============================================================================
void seedInitialData(RecordManager<Roommate>& roommates,
                     RecordManager<Chore>& chores,
                     RecordManager<Expense>& expenses) {
    roommates.emplaceRecord("Alex Chen", "alex@campus.edu", "Room A");
    roommates.emplaceRecord("Jordan Smith", "555-0142", "Room B");
    roommates.emplaceRecord("Taylor Swift", "taylor@peace.org", "Room C");

    chores.emplaceRecord("Vacuum Living Room Rug", "Alex Chen", false);
    chores.emplaceRecord("Empty Kitchen Trash & Recycling", "Jordan Smith", true);
    chores.emplaceRecord("Clean Bathroom & Restock Towels", "Taylor Swift", false);

    expenses.emplaceRecord("High-Speed Fiber Internet", 60.00, "Alex Chen");
    expenses.emplaceRecord("Apartment Groceries & Snacks", 125.50, "Jordan Smith");
    expenses.emplaceRecord("Dishwashing Soap & Paper Towels", 18.75, "Taylor Swift");
}

// ============================================================================
// MAIN APPLICATION ENTRY POINT
// ============================================================================
int main() {
    RecordManager<Roommate> roommates;
    RecordManager<Chore> chores;
    RecordManager<Expense> expenses;

    try {
        seedInitialData(roommates, chores, expenses);

        int choice = 0;
        while (choice != 5) {
            std::cout << "\n";
            printDivider('=');
            std::cout << "          ROOMMATE PEACE TREATY : HOUSEHOLD OOP MANAGER\n";
            std::cout << "      (C++ Object-Oriented Programming College Assignment)\n";
            printDivider('=');
            std::cout << " 1. Manage Roommates        (View / Add / Encapsulation Demo)\n";
            std::cout << " 2. Household Chores Board  (Track / Complete Tasks)\n";
            std::cout << " 3. Shared Expenses Ledger  (Record / View Expenditures)\n";
            std::cout << " 4. Combine Two Expenses    (Demonstrate Operator Overloading '+')\n";
            std::cout << " 5. Exit Program\n";
            printDivider('-');

            choice = getValidInt(1, 5);

            switch (choice) {
                case 1:
                    manageRoommatesMenu(roommates);
                    break;
                case 2:
                    manageChoresMenu(chores, roommates);
                    break;
                case 3:
                    manageExpensesMenu(expenses, roommates);
                    break;
                case 4:
                    demonstrateOperatorOverloading(expenses);
                    break;
                case 5:
                    std::cout << "\n";
                    printDivider('*');
                    std::cout << "  Thank you for using Roommate Peace Treaty!\n";
                    std::cout << "  \"Peace at home begins with clear OOP contracts!\"\n";
                    printDivider('*');
                    break;
                default:
                    break;
            }
        }
    } catch (const TreatyException& ex) {
        std::cout << "\n>> [Terminated] " << ex.what() << "\n";
        return 1;
    }

    return 0;
}
