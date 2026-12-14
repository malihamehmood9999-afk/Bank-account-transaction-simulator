#include <iostream>
#include <thread>
#include <vector>
#include <string>
#include "BankAccount.h"

using namespace std;

// Holds what one simulated user wants to do
struct UserRequest {
    int threadId;
    int choice;      // 1 = Deposit, 2 = Withdraw, 3 = Balance Inquiry
    double amount;
};

// This function runs INSIDE a thread and performs the operation the user chose
void handleUser(BankAccount& account, UserRequest req) {
    switch (req.choice) {
        case 1:
            account.deposit(req.threadId, req.amount);
            break;
        case 2:
            account.withdraw(req.threadId, req.amount);
            break;
        case 3:
            account.checkBalance(req.threadId);
            break;
        default:
            cout << "Thread " << req.threadId << ": Invalid choice, skipped.\n";
    }
}

int main() {
    cout << "=========================================\n";
    cout << " Bank Account Transaction Simulator (C++)\n";
    cout << " Concept Demo: Threads, Mutex, Sync\n";
    cout << "=========================================\n\n";

    // Step 1: Ask for the starting balance
    double initialBalance;
    cout << "Enter initial account balance: Rs.";
    cin >> initialBalance;

    BankAccount sharedAccount("Shared Account", initialBalance);

    // Step 2: Ask how many users (threads) will access the account
    int numUsers;
    cout << "\nHow many users (threads) will access this account? ";
    cin >> numUsers;

    vector<UserRequest> requests;

    // Step 3: Ask each user what they want to do
    for (int i = 1; i <= numUsers; i++) {
        UserRequest req;
        req.threadId = i;

        cout << "\n--- User " << i << " ---\n";
        cout << "1. Deposit\n2. Withdraw\n3. Balance Inquiry\n";
        cout << "Enter choice: ";
        cin >> req.choice;

        if (req.choice == 1 || req.choice == 2) {
            cout << "Enter amount: Rs.";
            cin >> req.amount;
        } else {
            req.amount = 0; // not needed for balance inquiry
        }

        requests.push_back(req);
    }

    cout << "\n=========================================\n";
    cout << " Running all users CONCURRENTLY now...\n";
    cout << "=========================================\n\n";

    // Step 4: Launch all users as real concurrent threads
    vector<thread> threads;
    for (auto& req : requests) {
        threads.push_back(thread(handleUser, ref(sharedAccount), req));
    }

    // Step 5: Wait for every thread to finish before printing final result
    for (auto& t : threads) {
        t.join();
    }

    cout << "\n=========================================\n";
    cout << "All transactions complete.\n";
    cout << "Final Balance: Rs." << sharedAccount.getBalance() << endl;
    cout << "Full log saved to transaction_log.txt\n";
    cout << "=========================================\n";

    return 0;
}