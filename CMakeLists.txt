cmake_minimum_required(VERSION 3.16)
project(BankingSystem VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(banking_system
    src/main.cpp
    src/menu.cpp
    src/bank.cpp
    src/account.cpp
    src/savings_account.cpp
    src/current_account.cpp
    src/transaction.cpp
    src/file_manager.cpp
)

target_include_directories(banking_system PRIVATE include)

if(MSVC)
    target_compile_options(banking_system PRIVATE /W4)
else()
    target_compile_options(banking_system PRIVATE -Wall -Wextra -Wpedantic)
endif()
