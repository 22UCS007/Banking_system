#include "transaction.hpp"

#include <iomanip>
#include <sstream>

namespace {

std::string transactionTypeToString(TransactionType type) {
    switch (type) {
        case TransactionType::Deposit:
            return "DEPOSIT";
        case TransactionType::Withdraw:
            return "WITHDRAW";
        case TransactionType::Transfer:
            return "TRANSFER";
    }
    return "UNKNOWN";
}

TransactionType transactionTypeFromString(const std::string& value) {
    if (value == "DEPOSIT") {
        return TransactionType::Deposit;
    }
    if (value == "WITHDRAW") {
        return TransactionType::Withdraw;
    }
    return TransactionType::Transfer;
}

}  // namespace

Transaction::Transaction(int id, int accountNumber, TransactionType type, int relatedAccount,
                         double amount, std::string timestamp)
    : id_(id),
      accountNumber_(accountNumber),
      type_(type),
      relatedAccount_(relatedAccount),
      amount_(amount),
      timestamp_(std::move(timestamp)) {}

int Transaction::id() const {
    return id_;
}

int Transaction::accountNumber() const {
    return accountNumber_;
}

TransactionType Transaction::type() const {
    return type_;
}

int Transaction::relatedAccount() const {
    return relatedAccount_;
}

double Transaction::amount() const {
    return amount_;
}

const std::string& Transaction::timestamp() const {
    return timestamp_;
}

std::string Transaction::typeLabel() const {
    return transactionTypeToString(type_);
}

std::string Transaction::toFileLine() const {
    std::ostringstream stream;
    stream << "TXN|" << id_ << '|' << accountNumber_ << '|' << transactionTypeToString(type_)
           << '|' << relatedAccount_ << '|' << std::fixed << std::setprecision(2) << amount_
           << '|' << timestamp_;
    return stream.str();
}

Transaction parseTransactionLine(const std::string& line) {
    std::istringstream stream(line);
    std::string tag;
    std::string idText;
    std::string accountText;
    std::string typeText;
    std::string relatedText;
    std::string amountText;
    std::string timestamp;

    std::getline(stream, tag, '|');
    std::getline(stream, idText, '|');
    std::getline(stream, accountText, '|');
    std::getline(stream, typeText, '|');
    std::getline(stream, relatedText, '|');
    std::getline(stream, amountText, '|');
    std::getline(stream, timestamp, '|');

    return Transaction(std::stoi(idText), std::stoi(accountText),
                       transactionTypeFromString(typeText), std::stoi(relatedText),
                       std::stod(amountText), timestamp);
}
