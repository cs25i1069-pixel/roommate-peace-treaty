# Roommate Peace Treaty - Household OOP Manager (C++17)
**Course:** Object-Oriented Programming (OOP) in C++  
**Project Title:** Roommate Peace Treaty  

---

## 1. Project Overview
The **"Roommate Peace Treaty"** is a terminal-based C++17 application that models shared apartment management across three core modules (`Roommate`, `Chore`, and `Expense`) plus operator overloading (`Expense + Expense`). All original mid-semester menus, constructors, encapsulation, and behavior are preserved while integrating post-mid-semester OOP concepts.

---

## 2. OOP Concepts Demonstrated

### Mid-Semester Concepts (Preserved)
- **Encapsulation:** Private data members with `const` getters and mutating setters across `Roommate`, `Chore`, and `Expense`.
- **Constructors:** Default and parameterized constructors in every domain class.
- **Operator Overloading:** Binary `+` operator in `Expense` (`Expense operator+(const Expense& other) const`).

### Post-Mid-Semester Concepts (Integrated)
| Concept | Implementation |
| :--- | :--- |
| **Public Inheritance** | `Roommate`, `Chore`, and `Expense` publicly inherit from `TreatyRecord` ([TreatyRecord.h](TreatyRecord.h)). |
| **Protected Inheritance** | `RecordManagerBase : protected AuditBase` ([RecordManager.h](RecordManager.h)) restricts revision tracking to `RecordManager<T>`. |
| **Private Inheritance** | `ValidatedInputHelper : private StreamStateHelper` ([InputHelpers.h](InputHelpers.h)) encapsulates low-level stream state checks. |
| **Virtual Functions & Override** | `TreatyRecord::displayRecord()` and `TreatyRecord::getSummaryLine()` overridden with `override` in `Roommate`, `Chore`, and `Expense`. |
| **Runtime & Compile-Time Polymorphism** | Runtime dispatch via `const TreatyRecord&` in `displayPolymorphicRecord` and `main.cpp`; compile-time via `Expense::operator+`, `operator<<`, and templates. |
| **Function Templates** | `getValidatedRange<T>`, `readRawNumericInput<T>`, `displayManagedRecords<T>`, `selectRecordInteractive<T>`, `selectConstRecordInteractive<T>` ([InputHelpers.h](InputHelpers.h)). |
| **Class Template** | `RecordManager<T>` ([RecordManager.h](RecordManager.h)) manages `Roommate`, `Chore`, and `Expense` collections uniformly. |
| **Streams, State & Manipulators** | `std::cin`, `std::cout`, `std::ostringstream`, `operator<<`, `fail()`, `clear()`, `good()`, `eof()`, `setw()`, `setprecision()`, `fixed`, and `setfill()`. |
| **Exceptions, `throw;` & `noexcept`** | Custom hierarchy in [TreatyExceptions.h](TreatyExceptions.h); explicit `try`/`throw`/`catch` and `throw;` re-throwing for invalid inputs, negative/zero expenses, and invalid record selections; `noexcept` on destructors and non-throwing accessors/counters. |
| **STL Containers, Iterators & Algorithms** | `std::vector<T>`, `cbegin()`/`cend()` iterators, `std::for_each`, `std::count_if`, and `std::accumulate`. |

---

## 3. Changes to Invalid-Input Handling
- **Valid inputs** retain identical mid-semester behavior.
- **Invalid numeric inputs** (`std::cin.fail()`), **unexpected EOF** (`std::cin.eof()`), **non-positive expense amounts** (`<= 0.0`), and **out-of-range record selections** (`< 1` or `> count`) now explicitly throw domain exceptions (`InvalidInputException`, `InvalidExpenseException`, `InvalidSelectionException`), catch and re-throw (`throw;`) at validation boundaries, and recover cleanly with user-friendly messages.

---

## 4. Compilation Instructions (C++17)

### Option 1: Multi-File Modular Build
```bash
g++ -std=c++17 -Wall -Wextra TreatyRecord.cpp Roommate.cpp Chore.cpp Expense.cpp main.cpp -o RoommatePeaceTreaty
```

### Option 2: Single Standalone File Build
```bash
g++ -std=c++17 -Wall -Wextra RoommatePeaceTreaty_Standalone.cpp -o RoommatePeaceTreaty_Standalone
```
