#include "menu.hpp"

#include "bank.hpp"

#include <iomanip>
#include <iostream>
#include <limits>

Menu::Menu(Bank& bank) : bank_(bank) {}

void Menu::run() {
    bool running = true;

    while (running) {
        printHeader();
        printMainMenu();

        const int choice = readInt("Enter choice: ");

        switch (choice) {
            case 1:
                handleCreateAccount();
                break;
            case 2:
                handleViewAccount();
                break;
            case 3:
                handleDeposit();
                break;
            case 4:
                handleWithdraw();
                break;
            case 5:
                handleTransfer();
                break;
            case 6:
                handleTransactionHistory();
                break;
            case 7:
                handleListAccounts();
                break;
            case 8:
                if (bank_.save()) {
                    std::cout << "\nData saved successfully. Goodbye!\n";
                } else {
                    std::cout << "\nWarning: Failed to save data before exit.\n";
                }
                running = false;
                break;
            default:
                std::cout << "\nInvalid choice. Please try again.\n";
                pause();
                break;
        }
    }
}

void Menu::printHeader() const {
    std::cout << "\n========================================\n";
    std::cout << "        BANKING MANAGEMENT SYSTEM       \n";
    std::cout << "========================================\n";
}

void Menu::printMainMenu() const {
    std::cout << "1. Create New Account\n";
    std::cout << "2. View Account Details\n";
    std::cout << "3. Deposit Money\n";
    std::cout << "4. Withdraw Money\n";
    std::cout << "5. Transfer Money\n";
    std::cout << "6. View Transaction History\n";
    std::cout << "7. List All Accounts\n";
    std::cout << "8. Save and Exit\n";
    std::cout << "----------------------------------------\n";
}

void Menu::pause() const {
    std::cout << "\nPress Enter to continue...";
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

void Menu::handleCreateAccount() {
    std::cout << "\n--- Create New Account ---\n";
    std::cout << "Account Type:\n";
    std::cout << "1. Savings (min balance Rs 500)\n";
    std::cout << "2. Current (overdraft up to Rs 10000)\n";

    const int typeChoice = readInt("Select type: ");
    AccountType type = AccountType::Savings;
    if (typeChoice == 2) {
        type = AccountType::Current;
    } else if (typeChoice != 1) {
        std::cout << "Invalid account type.\n";
        pause();
        return;
    }

    const std::string name = readLine("Enter account holder name: ");
    const std::string phone = readLine("Enter phone number: ");
    const double openingBalance = readAmount("Enter opening balance: ");

    std::string errorMessage;
    const int accountNumber =
        bank_.createAccount(type, name, phone, openingBalance, errorMessage);

    if (accountNumber < 0) {
        std::cout << "Failed to create account: " << errorMessage << '\n';
    } else {
        std::cout << "Account created successfully.\n";
        std::cout << "Account Number: " << accountNumber << '\n';
    }

    pause();
}

void Menu::handleViewAccount() {
    std::cout << "\n--- View Account Details ---\n";
    const int accountNumber = readInt("Enter account number: ");
    const Account* account = bank_.findAccount(accountNumber);

    if (account == nullptr) {
        std::cout << "Account not found.\n";
        pause();
        return;
    }

    std::cout << std::fixed << std::setprecision(2);
    std::cout << "Account Number : " << account->accountNumber() << '\n';
    std::cout << "Holder Name    : " << account->holderName() << '\n';
    std::cout << "Phone          : " << account->phone() << '\n';
    std::cout << "Account Type   : " << account->typeName() << '\n';
    std::cout << "Balance        : Rs " << account->balance() << '\n';
    std::cout << "Rules          : " << account->ruleDescription() << '\n';

    pause();
}

void Menu::handleDeposit() {
    std::cout << "\n--- Deposit Money ---\n";
    const int accountNumber = readInt("Enter account number: ");
    const double amount = readAmount("Enter amount to deposit: ");

    std::string errorMessage;
    if (bank_.deposit(accountNumber, amount, errorMessage)) {
        const Account* account = bank_.findAccount(accountNumber);
        std::cout << "Deposit successful.\n";
        std::cout << "New balance: Rs " << std::fixed << std::setprecision(2)
                  << account->balance() << '\n';
    } else {
        std::cout << "Deposit failed: " << errorMessage << '\n';
    }

    pause();
}

void Menu::handleWithdraw() {
    std::cout << "\n--- Withdraw Money ---\n";
    const int accountNumber = readInt("Enter account number: ");
    const double amount = readAmount("Enter amount to withdraw: ");

    std::string errorMessage;
    if (bank_.withdraw(accountNumber, amount, errorMessage)) {
        const Account* account = bank_.findAccount(accountNumber);
        std::cout << "Withdrawal successful.\n";
        std::cout << "New balance: Rs " << std::fixed << std::setprecision(2)
                  << account->balance() << '\n';
    } else {
        std::cout << "Withdrawal failed: " << errorMessage << '\n';
    }

    pause();
}

void Menu::handleTransfer() {
    std::cout << "\n--- Transfer Money ---\n";
    const int fromAccount = readInt("Enter sender account number: ");
    const int toAccount = readInt("Enter receiver account number: ");
    const double amount = readAmount("Enter amount to transfer: ");

    std::string errorMessage;
    if (bank_.transfer(fromAccount, toAccount, amount, errorMessage)) {
        std::cout << "Transfer successful.\n";
        std::cout << "Sender new balance: Rs " << std::fixed << std::setprecision(2)
                  << bank_.findAccount(fromAccount)->balance() << '\n';
        std::cout << "Receiver new balance: Rs " << bank_.findAccount(toAccount)->balance()
                  << '\n';
    } else {
        std::cout << "Transfer failed: " << errorMessage << '\n';
    }

    pause();
}

void Menu::handleTransactionHistory() {
    std::cout << "\n--- Transaction History ---\n";
    const int accountNumber = readInt("Enter account number: ");

    if (bank_.findAccount(accountNumber) == nullptr) {
        std::cout << "Account not found.\n";
        pause();
        return;
    }

    const std::vector<Transaction> history = bank_.transactionHistory(accountNumber);
    if (history.empty()) {
        std::cout << "No transactions found for this account.\n";
        pause();
        return;
    }

    std::cout << std::left << std::setw(6) << "ID" << std::setw(12) << "Type"
              << std::setw(10) << "Related" << std::setw(12) << "Amount" << "Timestamp\n";
    std::cout << std::string(62, '-') << '\n';

    for (const Transaction& transaction : history) {
        std::cout << std::left << std::setw(6) << transaction.id() << std::setw(12)
                  << transaction.typeLabel() << std::setw(10) << transaction.relatedAccount()
                  << std::setw(12) << std::fixed << std::setprecision(2) << transaction.amount()
                  << transaction.timestamp() << '\n';
    }

    pause();
}

void Menu::handleListAccounts() {
    std::cout << "\n--- All Accounts ---\n";

    if (bank_.accounts().empty()) {
        std::cout << "No accounts found.\n";
        pause();
        return;
    }

    std::cout << std::left << std::setw(8) << "Acc No" << std::setw(12) << "Type"
              << std::setw(20) << "Name" << std::setw(14) << "Phone" << "Balance\n";
    std::cout << std::string(70, '-') << '\n';

    for (const auto& entry : bank_.accounts()) {
        const Account* account = entry.second.get();
        std::cout << std::left << std::setw(8) << account->accountNumber() << std::setw(12)
                  << account->typeName() << std::setw(20) << account->holderName()
                  << std::setw(14) << account->phone() << std::fixed << std::setprecision(2)
                  << account->balance() << '\n';
    }

    pause();
}

int Menu::readInt(const std::string& prompt) const {
    while (true) {
        std::cout << prompt;
        int value;
        if (std::cin >> value) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return value;
        }

        std::cout << "Invalid input. Please enter a whole number.\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

double Menu::readAmount(const std::string& prompt) const {
    while (true) {
        std::cout << prompt;
        double value;
        if (std::cin >> value) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return value;
        }

        std::cout << "Invalid input. Please enter a numeric amount.\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

std::string Menu::readLine(const std::string& prompt) const {
    std::cout << prompt;
    std::string value;
    std::getline(std::cin, value);
    return value;
}
