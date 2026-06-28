#include "current_account.hpp"

#include <sstream>

CurrentAccount::CurrentAccount(int accountNumber, std::string holderName, std::string phone,
                               double balance)
    : Account(accountNumber, std::move(holderName), std::move(phone), balance) {}

AccountType CurrentAccount::type() const {
    return AccountType::Current;
}

std::string CurrentAccount::typeName() const {
    return "Current";
}

bool CurrentAccount::canWithdraw(double amount) const {
    if (amount <= 0.0) {
        return false;
    }
    return (balance_ - amount) >= -kOverdraftLimit;
}

std::string CurrentAccount::ruleDescription() const {
    std::ostringstream stream;
    stream << "Overdraft limit: Rs " << kOverdraftLimit;
    return stream.str();
}
