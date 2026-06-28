#pragma once

#include <map>
#include <memory>
#include <string>
#include <vector>

#include "account.hpp"
#include "transaction.hpp"

class Bank {
public:
    explicit Bank(std::string dataFilePath);

    bool load();
    bool save() const;

    int createAccount(AccountType type, const std::string& holderName, const std::string& phone,
                      double openingBalance, std::string& errorMessage);

    bool deposit(int accountNumber, double amount, std::string& errorMessage);
    bool withdraw(int accountNumber, double amount, std::string& errorMessage);
    bool transfer(int fromAccount, int toAccount, double amount, std::string& errorMessage);

    Account* findAccount(int accountNumber);
    const Account* findAccount(int accountNumber) const;

    const std::map<int, std::unique_ptr<Account>>& accounts() const;
    std::vector<Transaction> transactionHistory(int accountNumber) const;
    std::vector<Transaction> allTransactions() const;

private:
    std::string dataFilePath_;
    std::map<int, std::unique_ptr<Account>> accounts_;
    std::vector<Transaction> transactions_;
    int nextAccountNumber_;
    int nextTransactionId_;

    void recordTransaction(int accountNumber, TransactionType type, int relatedAccount, double amount);
    std::string currentTimestamp() const;
    static bool isValidAmount(double amount);
};
