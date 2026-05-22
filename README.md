# Object-Oriented Banking Simulation Engine

A modern C++ banking application designed to showcase advanced Object-Oriented Programming (OOP) concepts, strict adherence to SOLID design principles, and memory-safe modern C++ resource management.

## 🚀 Key Features & Architectural Design

*   **SOLID Principle Compliance:** 
    *   **Interface Segregation Principle (ISP):** Split into `DepositOnlyAccount` and `WithdrawableAccount` interfaces to prevent specialized accounts (like Fixed Term accounts) from being forced to implement illegal actions like ad-hoc withdrawals.
    *   **Liskov Substitution Principle (LSP):** Base interface pointers can safely substitute any derived account type without breaking the program runtime execution behavior.
*   **Modern C++ Memory Safety:** Complete elimination of raw pointers and manual `new`/`delete` allocations in favor of automated resource tracking via smart pointers (`std::shared_ptr`).
*   **Zero-Copy Efficiency:** Leverages **move semantics** (`std::move`) to pass account collections into the transaction processor without expensive memory overhead or deep copying.
*   **Compile-Time Verification:** Utilizes the `override` keyword to explicitly declare polymorphic overrides, ensuring signature mismatches are caught by the compiler rather than failing at runtime.

---

## 🛠️ Class Architecture

```text
       [ DepositOnlyAccount ]  <--- (Base Interface)
          /             \
         /               \
 [ FixedTermAccount ]   [ WithdrawableAccount ] <--- (Derived Interface)
                            /             \
                           /               \
                   [ SavingAccount ]   [ CurrentAccount ]
