#include "account.hpp"

#include <iostream>
#include <stdexcept>

Account::Account(int accountNumber, std::string holderName, std::string phone, double balance)
    : accountNumber_(accountNumber),
      holderName_(std::move(holderName)),
      phone_(std::move(phone)),
      balance_(balance) {}

int Account::accountNumber() const {
    return accountNumber_;
}

const std::string& Account::holderName() const {
    return holderName_;
}

const std::string& Account::phone() const {
    return phone_;
}

double Account::balance() const {
    return balance_;
}

void Account::deposit(double amount) {
    if (amount <= 0.0) {
        throw std::invalid_argument("Deposit amount must be positive.");
    }
    balance_ += amount;
}

bool Account::withdraw(double amount) {
    if (amount <= 0.0) {
        return false;
    }
    if (!canWithdraw(amount)) {
        return false;
    }
    balance_ -= amount;
    return true;
}
