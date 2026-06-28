#pragma once

#include <map>
#include <memory>
#include <string>
#include <vector>

#include "account.hpp"
#include "transaction.hpp"

class FileManager {
public:
    static bool load(const std::string& filePath, std::map<int, std::unique_ptr<Account>>& accounts,
                     std::vector<Transaction>& transactions, int& nextAccountNumber,
                     int& nextTransactionId, std::string& errorMessage);

    static bool save(const std::string& filePath,
                     const std::map<int, std::unique_ptr<Account>>& accounts,
                     const std::vector<Transaction>& transactions, std::string& errorMessage);
};
