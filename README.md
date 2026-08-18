# 🏦 Banking System

A console-based Banking System developed in C++ that allows users to manage customers, bank accounts, deposits, withdrawals, fund transfers, and transaction history.

The system supports file-based data persistence, so customer details, account information, balances, transactions, and ID counters are retained even after the program is closed.

## ✨ Features

- 👤 Create customer profiles
- 🏦 Create bank accounts
- 💰 Deposit money
- 💸 Withdraw money
- 🔄 Transfer funds between accounts
- 📋 View account details
- 🧾 View transaction history
- 👥 View customer details
- 📊 View all accounts
- 🔢 Automatic customer, account, and transaction ID generation
- ✅ Input validation and error handling
- 💾 Persistent data storage using text files
- 🔁 Automatically load previously saved data when the program starts

## 🛠️ Technologies Used

- C++
- Object-Oriented Programming (OOP)
- File Handling
- STL `vector`
- Standard C++ Libraries

## 📂 Project Structure

```text
CodeAlpha_Banking_System/
├── main.cpp
├── README.md
└── .gitignore
```

## 💾 Local Data Files

The application creates the following files locally to store banking data:

```text
customers.txt
accounts.txt
ids.txt
```

These files are intentionally excluded from GitHub using `.gitignore` because they contain local banking/test data.

## 🏗️ Classes

### Customer

Stores customer information such as:

- Customer ID
- Name
- Phone number
- Linked account numbers

### Account

Manages:

- Account number
- Customer ID
- Account balance
- Deposits
- Withdrawals
- Fund transfers
- Transaction history

### Transaction

Stores details of individual transactions:

- Transaction ID
- Transaction type
- Amount
- Description

## 📋 Main Menu

```text
========================================
             BANKING SYSTEM
========================================
1.  Create Customer
2.  Create Account
3.  Deposit Money
4.  Withdraw Money
5.  Transfer Funds
6.  View Account
7.  Transaction History
8.  Customer Details
9.  View All Accounts
10. Exit
----------------------------------------
Enter your choice (1-10):
```

## 💾 Data Persistence

The system saves banking data to local text files when the application exits.

When the application starts again, the previously saved information is loaded automatically.

This allows:

- Customer data to persist
- Account balances to persist
- Transaction history to persist
- Customer-account relationships to persist
- ID counters to continue from their previous values

For example, an account created during a previous session can still be accessed using its account number after restarting the application.

## 🔐 Input Validation

The system handles invalid inputs such as:

- Invalid menu choices
- Invalid customer IDs
- Invalid account numbers
- Invalid phone numbers
- Negative deposit amounts
- Negative withdrawal amounts
- Insufficient account balance
- Non-existent accounts
- Non-existent customers
- Transfers to the same account
- Invalid transfer amounts

## 🔄 Fund Transfer

The system supports transferring money between two existing accounts.

During a successful transfer:

1. The sender's balance is decreased.
2. The receiver's balance is increased.
3. A transfer transaction is recorded for the sender.
4. A transfer transaction is recorded for the receiver.

## 🧾 Transaction History

Every successful financial operation is recorded with:

- Transaction ID
- Transaction Type
- Amount
- Description

Example:

```text
TX101     Deposit             Rs. 5000.00     Initial deposit
TX102     Deposit             Rs. 2000.00     Cash deposit
TX103     Withdrawal          Rs. 200.00      Cash withdrawal
TX105     Transfer Sent       Rs. 3000.00     To Account: 5002
```

## ▶️ How to Run

### Compile

Make sure you are inside the project directory and run:

```bash
g++ main.cpp -o main
```

### Run

```bash
./main
```

## 🧪 Example Workflow

```text
Create Customer
      ↓
Create Account
      ↓
Deposit Money
      ↓
Withdraw Money
      ↓
Create Another Account
      ↓
Transfer Funds
      ↓
View Account
      ↓
View Transaction History
      ↓
Exit
      ↓
Data Saved
      ↓
Run Again
      ↓
Previous Data Loaded
```

## 👨‍💻 Author

**Soumya K**

## 📌 Project

This project was developed as part of the **CodeAlpha Internship**.