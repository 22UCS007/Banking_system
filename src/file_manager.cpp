#include "file_manager.hpp"

#include "current_account.hpp"
#include "savings_account.hpp"

#include <filesystem>
#include <fstream>
#include <iomanip>
#include <algorithm>
#include <sstream>

namespace {

std::unique_ptr<Account> createAccountFromParts(const std::string& typeName, int accountNumber,
                                                const std::string& holderName,
                                                const std::string& phone, double balance) {
    if (typeName == "Savings") {
        return std::make_unique<SavingsAccount>(accountNumber, holderName, phone, balance);
    }
    return std::make_unique<CurrentAccount>(accountNumber, holderName, phone, balance);
}

}  // namespace

bool FileManager::load(const std::string& filePath,
                       std::map<int, std::unique_ptr<Account>>& accounts,
                       std::vector<Transaction>& transactions, int& nextAccountNumber,
                       int& nextTransactionId, std::string& errorMessage) {
    accounts.clear();
    transactions.clear();
    nextAccountNumber = 1001;
    nextTransactionId = 1;

    if (!std::filesystem::exists(filePath)) {
        return true;
    }

    std::ifstream input(filePath);
    if (!input.is_open()) {
        errorMessage = "Unable to open data file for reading.";
        return false;
    }

    std::string line;
    while (std::getline(input, line)) {
        if (line.empty() || line[0] == '#') {
            continue;
        }

        if (line.rfind("ACC|", 0) == 0) {
            std::istringstream stream(line);
            std::string tag;
            std::string accountText;
            std::string typeName;
            std::string holderName;
            std::string phone;
            std::string balanceText;

            std::getline(stream, tag, '|');
            std::getline(stream, accountText, '|');
            std::getline(stream, typeName, '|');
            std::getline(stream, holderName, '|');
            std::getline(stream, phone, '|');
            std::getline(stream, balanceText, '|');

            const int accountNumber = std::stoi(accountText);
            const double balance = std::stod(balanceText);
            accounts[accountNumber] =
                createAccountFromParts(typeName, accountNumber, holderName, phone, balance);
            nextAccountNumber = std::max(nextAccountNumber, accountNumber + 1);
            continue;
        }

        if (line.rfind("TXN|", 0) == 0) {
            Transaction transaction = parseTransactionLine(line);
            transactions.push_back(transaction);
            nextTransactionId = std::max(nextTransactionId, transaction.id() + 1);
        }
    }

    return true;
}

bool FileManager::save(const std::string& filePath,
                       const std::map<int, std::unique_ptr<Account>>& accounts,
                       const std::vector<Transaction>& transactions, std::string& errorMessage) {
    const std::filesystem::path path(filePath);
    if (path.has_parent_path()) {
        std::error_code errorCode;
        std::filesystem::create_directories(path.parent_path(), errorCode);
    }

    std::ofstream output(filePath, std::ios::trunc);
    if (!output.is_open()) {
        errorMessage = "Unable to open data file for writing.";
        return false;
    }

    output << "# Banking System Data File\n";
    output << "# Format: ACC|id|type|name|phone|balance\n";
    output << "# Format: TXN|id|account|type|related|amount|timestamp\n\n";

    for (const auto& entry : accounts) {
        const Account* account = entry.second.get();
        output << "ACC|" << account->accountNumber() << '|' << account->typeName() << '|'
               << account->holderName() << '|' << account->phone() << '|' << std::fixed
               << std::setprecision(2) << account->balance() << '\n';
    }

    if (!accounts.empty() && !transactions.empty()) {
        output << '\n';
    }

    for (const Transaction& transaction : transactions) {
        output << transaction.toFileLine() << '\n';
    }

    return true;
}
