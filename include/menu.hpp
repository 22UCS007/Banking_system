#pragma once

#include <string>

class Bank;

class Menu {
public:
    explicit Menu(Bank& bank);

    void run();

private:
    Bank& bank_;

    void printHeader() const;
    void printMainMenu() const;
    void pause() const;

    void handleCreateAccount();
    void handleViewAccount();
    void handleDeposit();
    void handleWithdraw();
    void handleTransfer();
    void handleTransactionHistory();
    void handleListAccounts();

    int readInt(const std::string& prompt) const;
    double readAmount(const std::string& prompt) const;
    std::string readLine(const std::string& prompt) const;
};
