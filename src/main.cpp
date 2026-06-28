#include "bank.hpp"
#include "menu.hpp"

#include <filesystem>
#include <iostream>

int main() {
    const std::string dataFile = "data/bank_data.txt";
    Bank bank(dataFile);

    if (!bank.load()) {
        std::cerr << "Failed to load bank data.\n";
        return 1;
    }

    if (bank.accounts().empty() && !std::filesystem::exists(dataFile)) {
        std::cout << "Welcome! No saved data found. Starting with an empty bank.\n";
    } else {
        std::cout << "Bank data loaded from " << dataFile << ".\n";
        std::cout << "Accounts loaded: " << bank.accounts().size() << '\n';
    }

    Menu menu(bank);
    menu.run();

    return 0;
}
