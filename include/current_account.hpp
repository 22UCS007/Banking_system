#pragma once

#include "account.hpp"

class CurrentAccount : public Account {
public:
    static constexpr double kOverdraftLimit = 10000.0;

    CurrentAccount(int accountNumber, std::string holderName, std::string phone, double balance);

    AccountType type() const override;
    std::string typeName() const override;
    bool canWithdraw(double amount) const override;
    std::string ruleDescription() const override;
};
