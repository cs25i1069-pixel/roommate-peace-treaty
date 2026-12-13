#include "Expense.h"
#include <sstream>

// Default Constructor
Expense::Expense()
    : TreatyRecord("Expense"), description("General Expense"), amount(0.0), paidBy("Shared") {}

// Parameterized Constructor: validates amount using explicit throw
Expense::Expense(const std::string& description, double amount, const std::string& paidBy)
    : TreatyRecord("Expense"), description(description), amount(0.0), paidBy(paidBy) {
    setAmount(amount);
}

// Getters
std::string Expense::getDescription() const {
    return description;
}

double Expense::getAmount() const noexcept {
    return amount;
}

std::string Expense::getPaidBy() const {
    return paidBy;
}

// Setters
void Expense::setDescription(const std::string& description) {
    this->description = description;
}

void Expense::setAmount(double amount) {
    // Explicit exception throwing for invalid negative monetary amounts
    if (amount < 0.0) {
        throw InvalidExpenseException("Expense amount cannot be negative.");
    }
    this->amount = amount;
}

void Expense::setPaidBy(const std::string& paidBy) {
    this->paidBy = paidBy;
}

// Original display function preserved; delegates to virtual displayRecord
void Expense::displayExpenseDetails() const {
    displayRecord(std::cout);
}

// Virtual function override (Runtime Polymorphism) with fixed, setprecision(2), setw(), setfill()
void Expense::displayRecord(std::ostream& os) const {
    std::ostringstream amtStream;
    amtStream << "$" << std::fixed << std::setprecision(2) << amount;

    printFormattedField(os, "Item / Desc", description);
    printFormattedField(os, "Amount", amtStream.str());
    printFormattedField(os, "Paid By", paidBy);
}

// Virtual function override returning formatted summary line
std::string Expense::getSummaryLine() const {
    std::ostringstream oss;
    oss << description << " - $" << std::fixed << std::setprecision(2) << amount
        << " (Paid by " << paidBy << ")";
    return oss.str();
}

// Compile-time Polymorphism: Overloaded binary '+' operator preserved
Expense Expense::operator+(const Expense& other) const {
    std::string combinedDesc = this->description + " + " + other.description;
    double totalAmount = this->amount + other.amount;
    std::string combinedPayer;

    if (this->paidBy == other.paidBy) {
        combinedPayer = this->paidBy;
    } else {
        combinedPayer = this->paidBy + " & " + other.paidBy;
    }

    return Expense(combinedDesc, totalAmount, combinedPayer);
}

// Overloaded stream insertion operator
std::ostream& operator<<(std::ostream& os, const Expense& expense) {
    expense.displayRecord(os);
    return os;
}
