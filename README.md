# Bank Account Transaction Simulator (C++)

A console-based simulator that demonstrates **multithreading and synchronization** in C++.
Multiple users (threads) access one shared bank account at the same time, and a **mutex** protects the balance so no transaction corrupts it.

## Features
- Deposit, Withdraw, and Balance Inquiry operations
- Each user runs as a separate concurrent thread
- `std::mutex` with `std::lock_guard` protects the critical section
- Overdraw protection (insufficient funds check)
- Invalid amount validation
- Every transaction is timestamped and saved to `transaction_log.txt`

## Concepts Demonstrated
- Threads (`std::thread`)
- Critical Section and Mutual Exclusion (`std::mutex`)
- Race condition prevention
- RAII locking (`std::lock_guard`)
- File logging

## Project Structure
- `main.cpp` : Program entry, creates and joins threads
- `BankAccount.h` : BankAccount class with mutex-protected operations

## How to Compile and Run

```bash
g++ main.cpp -o simulator -pthread
./simulator
```
On Windows: `simulator.exe`

## Sample Output
```
[22:05:34] Thread 2: Deposited Rs.19999 | New Balance: Rs.29999
[22:05:34] Thread 4: Withdrew Rs.1233 | New Balance: Rs.28766
[22:05:34] Thread 3: Balance Inquiry -> Rs.28754
```

## Usage
1. Enter the initial balance
2. Enter the number of users (threads)
3. For each user, choose Deposit, Withdraw, or Balance Inquiry
4. All users then run concurrently and the final balance is displayed
