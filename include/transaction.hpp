#pragma once

#include <string>

enum class TransactionType { Deposit, Withdraw, Transfer };

class Transaction {
public:
    Transaction(int id, int accountNumber, TransactionType type, int relatedAccount,
                double amount, std::string timestamp);

    int id() const;
    int accountNumber() const;
    TransactionType type() const;
    int relatedAccount() const;
    double amount() const;
    const std::string& timestamp() const;

    std::string typeLabel() const;
    std::string toFileLine() const;

private:
    int id_;
    int accountNumber_;
    TransactionType type_;
    int relatedAccount_;
    double amount_;
    std::string timestamp_;
};

Transaction parseTransactionLine(const std::string& line);
