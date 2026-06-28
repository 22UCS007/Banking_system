#include "bank.hpp"

#include "current_account.hpp"
#include "file_manager.hpp"
#include "savings_account.hpp"

#include <chrono>
#include <ctime>
#include <iomanip>
#include <sstream>

Bank::Bank(std::string dataFilePath)
    : dataFilePath_(std::move(dataFilePath)), nextAccountNumber_(1001), nextTransactionId_(1) {}

bool Bank::load() {
    std::string errorMessage;
    if (!FileManager::load(dataFilePath_, accounts_, transactions_, nextAccountNumber_,
                           nextTransactionId_, errorMessage)) {
        return false;
    }
    return true;
}

bool Bank::save() const {
    std::string errorMessage;
    return FileManager::save(dataFilePath_, accounts_, transactions_, errorMessage);
}

int Bank::createAccount(AccountType type, const std::string& holderName, const std::string& phone,
                        double openingBalance, std::string& errorMessage) {
    if (holderName.empty()) {
        errorMessage = "Account holder name cannot be empty.";
        return -1;
    }
    if (phone.empty()) {
        errorMessage = "Phone number cannot be empty.";
        return -1;
    }
    if (openingBalance < 0.0) {
        errorMessage = "Opening balance cannot be negative.";
        return -1;
    }
    if (type == AccountType::Savings && openingBalance < SavingsAccount::kMinBalance) {
        errorMessage = "Savings account needs at least Rs 500 opening balance.";
        return -1;
    }

    const int accountNumber = nextAccountNumber_++;
    std::unique_ptr<Account> account;

    if (type == AccountType::Savings) {
        account = std::make_unique<SavingsAccount>(accountNumber, holderName, phone, openingBalance);
    } else {
        account = std::make_unique<CurrentAccount>(accountNumber, holderName, phone, openingBalance);
    }

    accounts_[accountNumber] = std::move(account);

    if (openingBalance > 0.0) {
        recordTransaction(accountNumber, TransactionType::Deposit, 0, openingBalance);
    }

    save();
    return accountNumber;
}

bool Bank::deposit(int accountNumber, double amount, std::string& errorMessage) {
    if (!isValidAmount(amount)) {
        errorMessage = "Amount must be greater than zero.";
        return false;
    }

    Account* account = findAccount(accountNumber);
    if (account == nullptr) {
        errorMessage = "Account not found.";
        return false;
    }

    account->deposit(amount);
    recordTransaction(accountNumber, TransactionType::Deposit, 0, amount);
    save();
    return true;
}

bool Bank::withdraw(int accountNumber, double amount, std::string& errorMessage) {
    if (!isValidAmount(amount)) {
        errorMessage = "Amount must be greater than zero.";
        return false;
    }

    Account* account = findAccount(accountNumber);
    if (account == nullptr) {
        errorMessage = "Account not found.";
        return false;
    }

    if (!account->withdraw(amount)) {
        errorMessage = "Withdrawal failed. Check balance and account rules.";
        return false;
    }

    recordTransaction(accountNumber, TransactionType::Withdraw, 0, amount);
    save();
    return true;
}

bool Bank::transfer(int fromAccount, int toAccount, double amount, std::string& errorMessage) {
    if (fromAccount == toAccount) {
        errorMessage = "Cannot transfer to the same account.";
        return false;
    }
    if (!isValidAmount(amount)) {
        errorMessage = "Amount must be greater than zero.";
        return false;
    }

    Account* sender = findAccount(fromAccount);
    Account* receiver = findAccount(toAccount);

    if (sender == nullptr || receiver == nullptr) {
        errorMessage = "One or both accounts were not found.";
        return false;
    }

    if (!sender->withdraw(amount)) {
        errorMessage = "Transfer failed. Sender does not have enough balance.";
        return false;
    }

    receiver->deposit(amount);
    recordTransaction(fromAccount, TransactionType::Transfer, toAccount, amount);
    recordTransaction(toAccount, TransactionType::Transfer, fromAccount, amount);
    save();
    return true;
}

Account* Bank::findAccount(int accountNumber) {
    auto iterator = accounts_.find(accountNumber);
    if (iterator == accounts_.end()) {
        return nullptr;
    }
    return iterator->second.get();
}

const Account* Bank::findAccount(int accountNumber) const {
    auto iterator = accounts_.find(accountNumber);
    if (iterator == accounts_.end()) {
        return nullptr;
    }
    return iterator->second.get();
}

const std::map<int, std::unique_ptr<Account>>& Bank::accounts() const {
    return accounts_;
}

std::vector<Transaction> Bank::transactionHistory(int accountNumber) const {
    std::vector<Transaction> history;
    for (const Transaction& transaction : transactions_) {
        if (transaction.accountNumber() == accountNumber) {
            history.push_back(transaction);
        }
    }
    return history;
}

std::vector<Transaction> Bank::allTransactions() const {
    return transactions_;
}

void Bank::recordTransaction(int accountNumber, TransactionType type, int relatedAccount,
                             double amount) {
    transactions_.emplace_back(nextTransactionId_++, accountNumber, type, relatedAccount, amount,
                               currentTimestamp());
}

std::string Bank::currentTimestamp() const {
    const auto now = std::chrono::system_clock::now();
    const std::time_t timeValue = std::chrono::system_clock::to_time_t(now);

    std::tm localTime {};
#if defined(_WIN32)
    localtime_s(&localTime, &timeValue);
#else
    localtime_r(&timeValue, &localTime);
#endif

    std::ostringstream stream;
    stream << std::put_time(&localTime, "%Y-%m-%d %H:%M:%S");
    return stream.str();
}

bool Bank::isValidAmount(double amount) {
    return amount > 0.0;
}
