#include "savings_account.hpp"

#include <sstream>

SavingsAccount::SavingsAccount(int accountNumber, std::string holderName, std::string phone,
                               double balance)
    : Account(accountNumber, std::move(holderName), std::move(phone), balance) {}

AccountType SavingsAccount::type() const {
    return AccountType::Savings;
}

std::string SavingsAccount::typeName() const {
    return "Savings";
}

bool SavingsAccount::canWithdraw(double amount) const {
    if (amount <= 0.0) {
        return false;
    }
    if (amount > kMaxWithdrawal) {
        return false;
    }
    return (balance_ - amount) >= kMinBalance;
}

std::string SavingsAccount::ruleDescription() const {
    std::ostringstream stream;
    stream << "Minimum balance: Rs " << kMinBalance
           << ", max withdrawal: Rs " << kMaxWithdrawal;
    return stream.str();
}
