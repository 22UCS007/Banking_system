#pragma once

#include <string>

enum class AccountType { Savings, Current };

class Account {
public:
    Account(int accountNumber, std::string holderName, std::string phone, double balance);
    virtual ~Account() = default;

    virtual AccountType type() const = 0;
    virtual std::string typeName() const = 0;
    virtual bool canWithdraw(double amount) const = 0;
    virtual std::string ruleDescription() const = 0;

    int accountNumber() const;
    const std::string& holderName() const;
    const std::string& phone() const;
    double balance() const;

    void deposit(double amount);
    bool withdraw(double amount);

protected:
    int accountNumber_;
    std::string holderName_;
    std::string phone_;
    double balance_;
};
