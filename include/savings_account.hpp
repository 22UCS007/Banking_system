#pragma once

#include "account.hpp"

class SavingsAccount : public Account {
public:
    static constexpr double kMinBalance = 500.0;
    static constexpr double kMaxWithdrawal = 50000.0;

    SavingsAccount(int accountNumber, std::string holderName, std::string phone, double balance);

    AccountType type() const override;
    std::string typeName() const override;
    bool canWithdraw(double amount) const override;
    std::string ruleDescription() const override;
};
