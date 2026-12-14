#ifndef BANK_ACCOUNT_H
#define BANK_ACCOUNT_H

#include <string>
#include <mutex>
#include <fstream>
#include <iostream>
#include <ctime>

class BankAccount {
private:
    std::string accountHolder;
    double balance;
    std::mutex accountMutex;   // Protects the shared balance (critical section lock)
    std::ofstream logFile;

    // Returns current timestamp as a string, used for transaction logs
    std::string getTimestamp() {
        time_t now = time(0);
        char buf[30];
        strftime(buf, sizeof(buf), "%H:%M:%S", localtime(&now));
        return std::string(buf);
    }

    // Writes a line to both console and the log file
    void logTransaction(const std::string& message) {
        std::cout << "[" << getTimestamp() << "] " << message << std::endl;
        if (logFile.is_open()) {
            logFile << "[" << getTimestamp() << "] " << message << std::endl;
        }
    }

public:
    BankAccount(std::string holder, double initialBalance)
        : accountHolder(holder), balance(initialBalance) {
        logFile.open("transaction_log.txt", std::ios::app);
        logFile << "\n----- New Simulation Session Started -----\n";
    }

    ~BankAccount() {
        if (logFile.is_open()) logFile.close();
    }

    // Deposit: Critical Section protected by mutex
    void deposit(int threadId, double amount) {
        std::lock_guard<std::mutex> lock(accountMutex); // Mutex locked automatically
        if (amount <= 0) {
            logTransaction("Thread " + std::to_string(threadId) + ": ERROR - Invalid deposit amount.");
            return;
        }
        balance += amount;
        logTransaction("Thread " + std::to_string(threadId) + ": Deposited Rs." +
                        std::to_string(amount) + " | New Balance: Rs." + std::to_string(balance));
    } // Mutex automatically unlocked here

    // Withdraw: Critical Section protected by mutex, prevents overdraw
    void withdraw(int threadId, double amount) {
        std::lock_guard<std::mutex> lock(accountMutex);
        if (amount <= 0) {
            logTransaction("Thread " + std::to_string(threadId) + ": ERROR - Invalid withdrawal amount.");
            return;
        }
        if (amount > balance) {
            logTransaction("Thread " + std::to_string(threadId) + ": ERROR - Insufficient funds for Rs." +
                            std::to_string(amount) + " (Balance: Rs." + std::to_string(balance) + ")");
            return;
        }
        balance -= amount;
        logTransaction("Thread " + std::to_string(threadId) + ": Withdrew Rs." +
                        std::to_string(amount) + " | New Balance: Rs." + std::to_string(balance));
    }

    // Balance Inquiry: also protected, since balance could be mid-update
    void checkBalance(int threadId) {
        std::lock_guard<std::mutex> lock(accountMutex);
        logTransaction("Thread " + std::to_string(threadId) + ": Balance Inquiry -> Rs." +
                        std::to_string(balance));
    }

    double getBalance() {
        std::lock_guard<std::mutex> lock(accountMutex);
        return balance;
    }

    std::string getHolderName() const {
        return accountHolder;
    }
};

#endif
