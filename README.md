# Banking Management System (C++)

A simple console-based banking application built with **C++17**, **OOP**, and **STL**. It supports account creation, deposits, withdrawals, transfers, transaction history, and file-based data persistence.

## Features

- Create **Savings** and **Current** accounts
- Deposit, withdraw, and transfer money
- View account details and transaction history
- Save/load data from a text file (`data/bank_data.txt`)
- Input validation and clear error messages

## OOP Concepts Used

| Concept | Where |
|---|---|
| **Inheritance** | `SavingsAccount` and `CurrentAccount` inherit from `Account` |
| **Polymorphism** | `Bank` uses `Account*` and calls virtual methods like `canWithdraw()` |
| **Encapsulation** | Balance is protected; changed only through `deposit()` / `withdraw()` |
| **Abstraction** | `Account` defines common interface with pure virtual methods |

## STL Used

- `std::map` — store accounts by account number
- `std::vector` — store transaction history
- `std::unique_ptr` — manage account objects safely
- `std::string`, `std::fstream` — text handling and file I/O

## Project Structure

```text
include/          Header files
src/              Source files
data/             Saved bank data
CMakeLists.txt    Build configuration
```

## Build and Run (Windows)

### Quick build (MinGW g++)

If you have MinGW installed:

```bat
build.bat
build\banking_system.exe
```

### Option 1: CMake + g++/MSVC

```bash
cd c:\Users\sagnikd\c++
mkdir build
cd build
cmake ..
cmake --build .
.\banking_system.exe
```

### Option 2: Visual Studio

1. Open folder `c:\Users\sagnikd\c++` in Visual Studio
2. Let CMake configure the project
3. Build and run `banking_system`

## Sample Demo Flow

1. Run the program — it loads 2 sample accounts from `data/bank_data.txt`
2. Choose **7** to list all accounts
3. Choose **3** to deposit Rs 2000 into account `1001`
4. Choose **5** to transfer Rs 1500 from account `1001` to `1002`
5. Choose **6** to view transaction history for account `1001`
6. Choose **8** to save and exit

## How to Explain This Project in an Interview

### 30-second pitch

> I built a console banking system in C++. I used an abstract Account class with Savings and Current subclasses. The Bank class handles all operations using STL map and vector. Data is saved to a text file so balances and transactions persist after the program closes.

### Class design

- `Account` — base class with virtual withdraw rules
- `SavingsAccount` — enforces minimum balance of Rs 500
- `CurrentAccount` — allows overdraft up to Rs 10,000
- `Bank` — business logic (create account, deposit, withdraw, transfer)
- `FileManager` — reads/writes the data file
- `Menu` — console UI only

### Example: transfer flow

1. User enters sender, receiver, and amount in `Menu`
2. `Bank::transfer()` validates accounts and amount
3. Sender's `withdraw()` runs polymorphic balance check
4. Receiver's `deposit()` adds the amount
5. Two transaction records are saved
6. `FileManager::save()` writes updated data to disk

### Good follow-up answers

- **Why map for accounts?** O(log n) lookup by account number
- **Why vector for transactions?** Append-only history is simple and fast
- **Why unique_ptr?** Automatic memory cleanup when accounts are removed
- **Future improvements?** SQLite database, login PIN, REST API

## Resume Bullet Points

- Developed a **C++17 Banking Management System** using **OOP** (inheritance, polymorphism, encapsulation) with Savings and Current account types.
- Implemented core banking operations (deposit, withdraw, transfer) with validation rules and **STL containers** (`map`, `vector`, `unique_ptr`).
- Added **file-based persistence** to store account balances and transaction history across program runs.

## Account Rules

| Type | Rule |
|---|---|
| Savings | Minimum balance Rs 500, max withdrawal Rs 50,000 |
| Current | Overdraft allowed up to Rs 10,000 |

## Author

Built as a resume portfolio project to demonstrate C++, OOP, and STL skills.
