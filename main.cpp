#include <iostream>
#include <sstream>
#include <vector>
#include <string>
#include <iomanip>
#include <cctype>
#include <limits>
#include <fstream>

using namespace std;

// ==================== FILE NAMES ====================

const string CUSTOMER_FILE = "customers.txt";
const string ACCOUNT_FILE = "accounts.txt";
const string ID_FILE = "ids.txt";

// ==================== GLOBAL IDENTIFIER COUNTERS ====================

int nextCustomerId = 1001;
int nextAccountNumber = 5001;
int nextTransactionId = 101;

// ==================== HELPER FUNCTIONS ====================

void clearInputBuffer() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

bool isValidPhone(const string& phone) {
    if (phone.length() < 7 || phone.length() > 15)
        return false;

    for (char c : phone) {
        if (!isdigit(static_cast<unsigned char>(c)) &&
            c != '+' && c != '-' && c != ' ') {
            return false;
        }
    }

    return true;
}

string trim(const string& str) {
    size_t first = str.find_first_not_of(" \t\n\r");

    if (first == string::npos)
        return "";

    size_t last = str.find_last_not_of(" \t\n\r");

    return str.substr(first, last - first + 1);
}

// ==================== TRANSACTION CLASS ====================

class Transaction {
private:
    string transactionId;
    string type;
    double amount;
    string description;

public:

    Transaction(string id, string t, double a, string d)
        : transactionId(id), type(t), amount(a), description(d) {}

    void display() const {
        cout << left
             << setw(10) << transactionId
             << setw(20) << type
             << "Rs. " << setw(12)
             << fixed << setprecision(2) << amount
             << description << endl;
    }

    // Getters used for saving data
    string getId() const {
        return transactionId;
    }

    string getType() const {
        return type;
    }

    double getAmount() const {
        return amount;
    }

    string getDescription() const {
        return description;
    }
};

// ==================== ACCOUNT CLASS ====================

class Account {
private:
    int accountNumber;
    int customerId;
    double balance;
    vector<Transaction> transactions;

public:

    Account(int accNo, int custId, double initialDeposit = 0.0) {
        accountNumber = accNo;
        customerId = custId;
        balance = 0.0;

        if (initialDeposit > 0) {
            deposit(initialDeposit, "Initial deposit");
        }
    }

    int getAccountNumber() const {
        return accountNumber;
    }

    int getCustomerId() const {
        return customerId;
    }

    double getBalance() const {
        return balance;
    }

    const vector<Transaction>& getTransactions() const {
        return transactions;
    }

    bool deposit(double amount,
                 const string& description = "Cash deposit") {

        if (amount <= 0)
            return false;

        balance += amount;

        string txId = "TX" + to_string(nextTransactionId++);

        transactions.emplace_back(
            txId,
            "Deposit",
            amount,
            description
        );

        return true;
    }

    bool withdraw(double amount,
                  const string& description = "Cash withdrawal") {

        if (amount <= 0 || amount > balance)
            return false;

        balance -= amount;

        string txId = "TX" + to_string(nextTransactionId++);

        transactions.emplace_back(
            txId,
            "Withdrawal",
            amount,
            description
        );

        return true;
    }

    void recordTransferSent(double amount, int recipientAccNo) {

        balance -= amount;

        string txId = "TX" + to_string(nextTransactionId++);

        transactions.emplace_back(
            txId,
            "Transfer Sent",
            amount,
            "To Account: " + to_string(recipientAccNo)
        );
    }

    void recordTransferReceived(double amount, int senderAccNo) {

        balance += amount;

        string txId = "TX" + to_string(nextTransactionId++);

        transactions.emplace_back(
            txId,
            "Transfer Received",
            amount,
            "From Account: " + to_string(senderAccNo)
        );
    }

    // Used when loading data from file
    void loadSavedData(double savedBalance,
                       const vector<Transaction>& savedTransactions) {

        balance = savedBalance;
        transactions = savedTransactions;
    }

    void displayAccount() const {

        cout << "\n========================================\n";
        cout << "            ACCOUNT DETAILS\n";
        cout << "========================================\n";

        cout << "Account Number : " << accountNumber << endl;
        cout << "Customer ID    : " << customerId << endl;
        cout << "Balance        : Rs. "
             << fixed << setprecision(2)
             << balance << endl;

        cout << "========================================\n";
    }

    void displayTransactions() const {

        cout << "\n======================================================================\n";
        cout << "                          TRANSACTION HISTORY\n";
        cout << "======================================================================\n";

        if (transactions.empty()) {

            cout << "No transactions recorded for this account.\n";
            cout << "======================================================================\n";

            return;
        }

        cout << left
             << setw(10) << "ID"
             << setw(20) << "Type"
             << setw(16) << "Amount"
             << "Description" << endl;

        cout << "----------------------------------------------------------------------\n";

        for (const auto& transaction : transactions) {
            transaction.display();
        }

        cout << "======================================================================\n";
    }
};

// ==================== CUSTOMER CLASS ====================

class Customer {
private:
    int customerId;
    string name;
    string phone;
    vector<int> accountNumbers;

public:

    Customer(int id, string n, string p)
        : customerId(id), name(n), phone(p) {}

    int getCustomerId() const {
        return customerId;
    }

    string getName() const {
        return name;
    }

    string getPhone() const {
        return phone;
    }

    void addAccount(int accountNumber) {
        accountNumbers.push_back(accountNumber);
    }

    const vector<int>& getAccountNumbers() const {
        return accountNumbers;
    }

    void displayCustomer() const {

        cout << "\n========================================\n";
        cout << "           CUSTOMER DETAILS\n";
        cout << "========================================\n";

        cout << "Customer ID : " << customerId << endl;
        cout << "Name        : " << name << endl;
        cout << "Phone       : " << phone << endl;

        cout << "\nAccounts:\n";

        if (accountNumbers.empty()) {

            cout << "  No accounts linked.\n";

        } else {

            for (int account : accountNumbers) {
                cout << "  - " << account << endl;
            }
        }

        cout << "========================================\n";
    }
};

// ==================== BANKING SYSTEM DATA ====================

vector<Customer> customers;
vector<Account> accounts;

// ==================== LOOKUP FUNCTIONS ====================

Customer* findCustomer(int customerId) {

    for (auto& customer : customers) {

        if (customer.getCustomerId() == customerId) {
            return &customer;
        }
    }

    return nullptr;
}

Account* findAccount(int accountNumber) {

    for (auto& account : accounts) {

        if (account.getAccountNumber() == accountNumber) {
            return &account;
        }
    }

    return nullptr;
}

// ==================== SAVE DATA ====================

void saveData() {

    // ---------- Save Customers ----------

    ofstream customerFile(CUSTOMER_FILE);

    if (customerFile) {

        for (const auto& customer : customers) {

            customerFile
                << customer.getCustomerId() << "|"
                << quoted(customer.getName()) << "|"
                << quoted(customer.getPhone()) << "|";

            const auto& accountNumbers =
                customer.getAccountNumbers();

            customerFile << accountNumbers.size();

            for (int accountNumber : accountNumbers) {
                customerFile << "|" << accountNumber;
            }

            customerFile << "\n";
        }

        customerFile.close();
    }

    // ---------- Save Accounts ----------

    ofstream accountFile(ACCOUNT_FILE);

    if (accountFile) {

        for (const auto& account : accounts) {

            accountFile
                << account.getAccountNumber() << "|"
                << account.getCustomerId() << "|"
                << fixed << setprecision(2)
                << account.getBalance() << "|";

            const auto& transactions =
                account.getTransactions();

            accountFile << transactions.size();

            for (const auto& transaction : transactions) {

                accountFile
                    << "|"
                    << quoted(transaction.getId())
                    << "|"
                    << quoted(transaction.getType())
                    << "|"
                    << transaction.getAmount()
                    << "|"
                    << quoted(transaction.getDescription());
            }

            accountFile << "\n";
        }

        accountFile.close();
    }

    // ---------- Save ID Counters ----------

    ofstream idFile(ID_FILE);

    if (idFile) {

        idFile << nextCustomerId << "\n";
        idFile << nextAccountNumber << "\n";
        idFile << nextTransactionId << "\n";

        idFile.close();
    }
}

// ==================== LOAD DATA ====================

void loadData() {

    customers.clear();
    accounts.clear();

    // ---------- Load Customers ----------

    ifstream customerFile(CUSTOMER_FILE);

    if (customerFile) {

        string line;

        while (getline(customerFile, line)) {

            if (line.empty())
                continue;

            size_t pos = 0;

            // Customer ID
            pos = line.find('|');

            if (pos == string::npos)
                continue;

            int customerId =
                stoi(line.substr(0, pos));

            size_t start = pos + 1;

            // Name
            pos = line.find('|', start);

            if (pos == string::npos)
                continue;

            string nameText =
                line.substr(start, pos - start);

            string name;

            {
                istringstream iss(nameText);
                iss >> quoted(name);
            }

            start = pos + 1;

            // Phone
            pos = line.find('|', start);

            if (pos == string::npos)
                continue;

            string phoneText =
                line.substr(start, pos - start);

            string phone;

            {
                istringstream iss(phoneText);
                iss >> quoted(phone);
            }

            start = pos + 1;

            // Number of accounts
            pos = line.find('|', start);

            int accountCount;

            if (pos == string::npos) {

                accountCount =
                    stoi(line.substr(start));

            } else {

                accountCount =
                    stoi(line.substr(start, pos - start));
            }

            Customer customer(
                customerId,
                name,
                phone
            );

            start = (pos == string::npos)
                        ? line.length()
                        : pos + 1;

            for (int i = 0;
                 i < accountCount;
                 i++) {

                pos = line.find('|', start);

                string accountText;

                if (pos == string::npos) {

                    accountText =
                        line.substr(start);

                    start = line.length();

                } else {

                    accountText =
                        line.substr(start,
                                    pos - start);

                    start = pos + 1;
                }

                if (!accountText.empty()) {

                    customer.addAccount(
                        stoi(accountText)
                    );
                }
            }

            customers.push_back(customer);
        }

        customerFile.close();
    }

    // ---------- Load Accounts ----------

    ifstream accountFile(ACCOUNT_FILE);

    if (accountFile) {

        string line;

        while (getline(accountFile, line)) {

            if (line.empty())
                continue;

            size_t start = 0;
            size_t pos;

            // Account number
            pos = line.find('|');

            if (pos == string::npos)
                continue;

            int accountNumber =
                stoi(line.substr(0, pos));

            start = pos + 1;

            // Customer ID
            pos = line.find('|', start);

            if (pos == string::npos)
                continue;

            int customerId =
                stoi(line.substr(start, pos - start));

            start = pos + 1;

            // Balance
            pos = line.find('|', start);

            if (pos == string::npos)
                continue;

            double balance =
                stod(line.substr(start, pos - start));

            start = pos + 1;

            // Transaction count
            pos = line.find('|', start);

            int transactionCount;

            if (pos == string::npos) {

                transactionCount =
                    stoi(line.substr(start));

            } else {

                transactionCount =
                    stoi(line.substr(start, pos - start));
            }

            vector<Transaction> savedTransactions;

            start = (pos == string::npos)
                        ? line.length()
                        : pos + 1;

            // Load transactions
            for (int i = 0;
                 i < transactionCount;
                 i++) {

                // Transaction ID
                pos = line.find('|', start);

                if (pos == string::npos)
                    break;

                string idText =
                    line.substr(start, pos - start);

                string transactionId;

                {
                    istringstream iss(idText);
                    iss >> quoted(transactionId);
                }

                start = pos + 1;

                // Transaction Type
                pos = line.find('|', start);

                if (pos == string::npos)
                    break;

                string typeText =
                    line.substr(start, pos - start);

                string type;

                {
                    istringstream iss(typeText);
                    iss >> quoted(type);
                }

                start = pos + 1;

                // Amount
                pos = line.find('|', start);

                if (pos == string::npos)
                    break;

                double amount =
                    stod(line.substr(start, pos - start));

                start = pos + 1;

                // Description
                pos = line.find('|', start);

                string descriptionText;

                if (pos == string::npos) {

                    descriptionText =
                        line.substr(start);

                    start = line.length();

                } else {

                    descriptionText =
                        line.substr(start,
                                    pos - start);

                    start = pos + 1;
                }

                string description;

                {
                    istringstream iss(descriptionText);
                    iss >> quoted(description);
                }

                savedTransactions.emplace_back(
                    transactionId,
                    type,
                    amount,
                    description
                );
            }

            Account account(
                accountNumber,
                customerId
            );

            account.loadSavedData(
                balance,
                savedTransactions
            );

            accounts.push_back(account);
        }

        accountFile.close();
    }

    // ---------- Load ID Counters ----------

    ifstream idFile(ID_FILE);

    if (idFile) {

        idFile >> nextCustomerId;
        idFile >> nextAccountNumber;
        idFile >> nextTransactionId;

        idFile.close();
    }
}

// ==================== CREATE CUSTOMER ====================

void createCustomer() {

    string name;
    string phone;

    cout << "\n========================================\n";
    cout << "           CREATE CUSTOMER\n";
    cout << "========================================\n";

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    while (true) {

        cout << "Enter customer name: ";

        getline(cin, name);

        name = trim(name);

        if (name.empty()) {

            cout << "[ERROR] Name cannot be empty.\n";

        } else {

            break;
        }
    }

    while (true) {

        cout << "Enter phone number: ";

        getline(cin, phone);

        phone = trim(phone);

        if (!isValidPhone(phone)) {

            cout << "[ERROR] Invalid phone number. "
                 << "Please enter a valid phone number (7-15 characters).\n";

        } else {

            break;
        }
    }

    Customer customer(
        nextCustomerId,
        name,
        phone
    );

    customers.push_back(customer);

    cout << "\n[SUCCESS] Customer profile created successfully!\n";
    cout << "Assigned Customer ID: "
         << nextCustomerId << endl;

    nextCustomerId++;

    saveData();
}

// ==================== CREATE ACCOUNT ====================

void createAccount() {

    int customerId;

    cout << "\n========================================\n";
    cout << "            CREATE ACCOUNT\n";
    cout << "========================================\n";

    cout << "Enter Customer ID: ";

    if (!(cin >> customerId)) {

        clearInputBuffer();

        cout << "\n[ERROR] Invalid Customer ID format!\n";

        return;
    }

    Customer* customer =
        findCustomer(customerId);

    if (customer == nullptr) {

        cout << "\n[ERROR] Customer not found!\n";

        return;
    }

    double initialDeposit;

    cout << "Enter initial deposit "
         << "(or 0 for zero-balance): Rs. ";

    if (!(cin >> initialDeposit) ||
        initialDeposit < 0) {

        clearInputBuffer();

        cout << "\n[ERROR] Invalid deposit amount!\n";

        return;
    }

    Account account(
        nextAccountNumber,
        customerId,
        initialDeposit
    );

    accounts.push_back(account);

    customer->addAccount(
        nextAccountNumber
    );

    cout << "\n[SUCCESS] Account created successfully!\n";

    cout << "Account Number  : "
         << nextAccountNumber << endl;

    cout << "Opening Balance : Rs. "
         << fixed << setprecision(2)
         << initialDeposit << endl;

    nextAccountNumber++;

    saveData();
}

// ==================== DEPOSIT ====================

void depositMoney() {

    int accountNumber;
    double amount;

    cout << "\n========================================\n";
    cout << "               DEPOSIT\n";
    cout << "========================================\n";

    cout << "Enter Account Number: ";

    if (!(cin >> accountNumber)) {

        clearInputBuffer();

        cout << "\n[ERROR] Invalid Account Number format!\n";

        return;
    }

    Account* account =
        findAccount(accountNumber);

    if (account == nullptr) {

        cout << "\n[ERROR] Account not found!\n";

        return;
    }

    cout << "Enter amount to deposit: Rs. ";

    if (!(cin >> amount) ||
        amount <= 0) {

        clearInputBuffer();

        cout << "\n[ERROR] Amount must be greater than zero.\n";

        return;
    }

    if (account->deposit(amount)) {

        cout << "\n[SUCCESS] Amount deposited successfully!\n";

        cout << "New Balance: Rs. "
             << fixed << setprecision(2)
             << account->getBalance()
             << endl;

        saveData();
    }
}

// ==================== WITHDRAW ====================

void withdrawMoney() {

    int accountNumber;
    double amount;

    cout << "\n========================================\n";
    cout << "              WITHDRAW\n";
    cout << "========================================\n";

    cout << "Enter Account Number: ";

    if (!(cin >> accountNumber)) {

        clearInputBuffer();

        cout << "\n[ERROR] Invalid Account Number format!\n";

        return;
    }

    Account* account =
        findAccount(accountNumber);

    if (account == nullptr) {

        cout << "\n[ERROR] Account not found!\n";

        return;
    }

    cout << "Enter amount to withdraw: Rs. ";

    if (!(cin >> amount) ||
        amount <= 0) {

        clearInputBuffer();

        cout << "\n[ERROR] Amount must be greater than zero.\n";

        return;
    }

    if (amount > account->getBalance()) {

        cout << "\n[ERROR] Insufficient balance.\n";

        cout << "Available Balance: Rs. "
             << fixed << setprecision(2)
             << account->getBalance()
             << endl;

        return;
    }

    if (account->withdraw(amount)) {

        cout << "\n[SUCCESS] Amount withdrawn successfully!\n";

        cout << "Remaining Balance: Rs. "
             << fixed << setprecision(2)
             << account->getBalance()
             << endl;

        saveData();
    }
}

// ==================== TRANSFER FUNDS ====================

void transferFunds() {

    int fromAccountNumber;
    int toAccountNumber;
    double amount;

    cout << "\n========================================\n";
    cout << "            TRANSFER FUNDS\n";
    cout << "========================================\n";

    cout << "Enter sender account number: ";

    if (!(cin >> fromAccountNumber)) {

        clearInputBuffer();

        cout << "\n[ERROR] Invalid sender account format!\n";

        return;
    }

    cout << "Enter receiver account number: ";

    if (!(cin >> toAccountNumber)) {

        clearInputBuffer();

        cout << "\n[ERROR] Invalid receiver account format!\n";

        return;
    }

    if (fromAccountNumber == toAccountNumber) {

        cout << "\n[ERROR] Sender and receiver "
             << "accounts cannot be the same!\n";

        return;
    }

    Account* sender =
        findAccount(fromAccountNumber);

    Account* receiver =
        findAccount(toAccountNumber);

    if (sender == nullptr) {

        cout << "\n[ERROR] Sender account does not exist!\n";

        return;
    }

    if (receiver == nullptr) {

        cout << "\n[ERROR] Receiver account does not exist!\n";

        return;
    }

    cout << "Enter amount to transfer: Rs. ";

    if (!(cin >> amount) ||
        amount <= 0) {

        clearInputBuffer();

        cout << "\n[ERROR] Transfer amount must be greater than zero.\n";

        return;
    }

    if (amount > sender->getBalance()) {

        cout << "\n[ERROR] Insufficient balance for transfer.\n";

        cout << "Available Balance: Rs. "
             << fixed << setprecision(2)
             << sender->getBalance()
             << endl;

        return;
    }

    sender->recordTransferSent(
        amount,
        toAccountNumber
    );

    receiver->recordTransferReceived(
        amount,
        fromAccountNumber
    );

    cout << "\n[SUCCESS] Transfer completed successfully!\n";

    cout << "Transferred Amount: Rs. "
         << fixed << setprecision(2)
         << amount << endl;

    cout << "Sender New Balance: Rs. "
         << fixed << setprecision(2)
         << sender->getBalance()
         << endl;

    saveData();
}

// ==================== VIEW ACCOUNT ====================

void viewAccount() {

    int accountNumber;

    cout << "\nEnter Account Number: ";

    if (!(cin >> accountNumber)) {

        clearInputBuffer();

        cout << "\n[ERROR] Invalid input format.\n";

        return;
    }

    Account* account =
        findAccount(accountNumber);

    if (account == nullptr) {

        cout << "\n[ERROR] Account not found!\n";

        return;
    }

    account->displayAccount();
}

// ==================== VIEW TRANSACTIONS ====================

void viewTransactions() {

    int accountNumber;

    cout << "\nEnter Account Number: ";

    if (!(cin >> accountNumber)) {

        clearInputBuffer();

        cout << "\n[ERROR] Invalid input format.\n";

        return;
    }

    Account* account =
        findAccount(accountNumber);

    if (account == nullptr) {

        cout << "\n[ERROR] Account not found!\n";

        return;
    }

    account->displayTransactions();
}

// ==================== VIEW CUSTOMER DETAILS ====================

void viewCustomerDetails() {

    int customerId;

    cout << "\nEnter Customer ID: ";

    if (!(cin >> customerId)) {

        clearInputBuffer();

        cout << "\n[ERROR] Invalid input format.\n";

        return;
    }

    Customer* customer =
        findCustomer(customerId);

    if (customer == nullptr) {

        cout << "\n[ERROR] Customer not found!\n";

    } else {

        customer->displayCustomer();
    }
}

// ==================== VIEW ALL ACCOUNTS ====================

void viewAllAccounts() {

    cout << "\n========================================================\n";
    cout << "                      ALL ACCOUNTS\n";
    cout << "========================================================\n";

    if (accounts.empty()) {

        cout << "No accounts registered in the system yet.\n";

        cout << "========================================================\n";

        return;
    }

    cout << left
         << setw(16) << "Account No."
         << setw(16) << "Customer ID"
         << "Balance" << endl;

    cout << "--------------------------------------------------------\n";

    for (const auto& account : accounts) {

        cout << left
             << setw(16)
             << account.getAccountNumber()

             << setw(16)
             << account.getCustomerId()

             << "Rs. "
             << fixed << setprecision(2)
             << account.getBalance()
             << endl;
    }

    cout << "========================================================\n";
}

// ==================== MAIN FUNCTION ====================

int main() {

    // Load previously saved data
    loadData();

    cout << "\n========================================\n";
    cout << "       BANKING SYSTEM - DATA LOADED\n";
    cout << "========================================\n";

    if (!customers.empty() || !accounts.empty()) {

        cout << "Previous banking data loaded successfully.\n";

        cout << "Customers : "
             << customers.size() << endl;

        cout << "Accounts  : "
             << accounts.size() << endl;

    } else {

        cout << "No previous data found. Starting fresh.\n";
    }

    int choice;

    do {

        cout << "\n========================================\n";
        cout << "             BANKING SYSTEM\n";
        cout << "========================================\n";

        cout << "1.  Create Customer\n";
        cout << "2.  Create Account\n";
        cout << "3.  Deposit Money\n";
        cout << "4.  Withdraw Money\n";
        cout << "5.  Transfer Funds\n";
        cout << "6.  View Account\n";
        cout << "7.  Transaction History\n";
        cout << "8.  Customer Details\n";
        cout << "9.  View All Accounts\n";
        cout << "10. Exit\n";

        cout << "----------------------------------------\n";

        cout << "Enter your choice (1-10): ";

        if (!(cin >> choice)) {

            clearInputBuffer();

            cout << "\n[ERROR] Please enter a valid number (1-10).\n";

            continue;
        }

        switch (choice) {

            case 1:
                createCustomer();
                break;

            case 2:
                createAccount();
                break;

            case 3:
                depositMoney();
                break;

            case 4:
                withdrawMoney();
                break;

            case 5:
                transferFunds();
                break;

            case 6:
                viewAccount();
                break;

            case 7:
                viewTransactions();
                break;

            case 8:
                viewCustomerDetails();
                break;

            case 9:
                viewAllAccounts();
                break;

            case 10:

                // Save one final time before exiting
                saveData();

                cout << "\n========================================\n";
                cout << "     Data saved successfully!\n";
                cout << "     Thank you for using the system!\n";
                cout << "========================================\n";

                break;

            default:

                cout << "\n[ERROR] Invalid choice! "
                     << "Please select between 1 and 10.\n";
        }

    } while (choice != 10);

    return 0;
}