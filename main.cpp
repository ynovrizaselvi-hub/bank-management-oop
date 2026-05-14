// Source: https://github.com/Essogbe/bank-management/blob/main/main.cpp
// Modified for OOP assignment: method separation, additional methods, clean main()

#include <iostream>
#include <vector>
#include <sstream>
#include <ctime>
#include <algorithm>
#include <iomanip>

#ifdef _WIN32
#define CLEAR_SCREEN "cls"
#else
#define CLEAR_SCREEN "clear"
#endif

using namespace std;

// ============================================================
//  CLASS DECLARATIONS
// ============================================================

class BankAccount {
private:
    string   name;
    int      accountNum;
    double   balance;
    string   accountType;
    vector<string> transactions;

public:
    // Constructor & Destructor
    BankAccount(string n, int ac, double bal, string type = "Savings");
    ~BankAccount();

    // --- Setters ---
    void setName(string n);
    void setBalance(double newBalance);
    void setAccountType(string type);

    // --- Getters ---
    string getName()        const;
    int    getAccountNum()  const;
    double getBalance()     const;
    string getAccountType() const;
    int    getTotalTransactions() const;

    // --- Core Operations ---
    void depositMoney(double money);
    void withdrawMoney(double taken);
    bool transferTo(BankAccount& target, double amount);

    // --- Transaction & Display ---
    void saveTransaction(const string& transactionType, double money);
    void displayTransactions() const;
    void displayAccountInfo()  const;

    // --- Utility ---
    bool   validateAmount(double amount) const;
    string getSummary()                  const;
};


class BankManagement {
private:
    vector<BankAccount> accounts;

    // --- Private helpers ---
    void handleCreateAccount();
    void handleShowAll();
    void handleSearch();
    void handleDeposit();
    void handleWithdraw();
    void handleTransfer();
    void handleDisplayTransactions();
    void handleModifyAccount();

public:
    // Account management
    void addAccount(const string& name, int accountNum, double balance,
                    const string& type = "Savings");
    void removeAccount(int accountNum);
    void showAccount(int index)    const;
    void showAllAccounts()         const;
    void showAccountSummary()      const;

    // Search / lookup
    int          searchAccount(int accountNum) const;
    BankAccount* findAccount(int accountNum);

    // Statistics
    double getTotalAssets()    const;
    int    getTotalAccounts()  const;
    void   displayStatistics() const;

    // Menu-driven interface (moved OUT of main)
    void showMainMenu()  const;
    void runMenuLoop();
};


// ============================================================
//  BankAccount  –  METHOD IMPLEMENTATIONS
// ============================================================

BankAccount::BankAccount(string n, int ac, double bal, string type)
    : name(n), accountNum(ac), balance(bal), accountType(type) {}

BankAccount::~BankAccount() {}

// --- Setters ---

void BankAccount::setName(string n) {
    name = n;
}

void BankAccount::setBalance(double newBalance) {
    balance = newBalance;
}

void BankAccount::setAccountType(string type) {
    accountType = type;
}

// --- Getters ---

string BankAccount::getName() const {
    return name;
}

int BankAccount::getAccountNum() const {
    return accountNum;
}

double BankAccount::getBalance() const {
    return balance;
}

string BankAccount::getAccountType() const {
    return accountType;
}

int BankAccount::getTotalTransactions() const {
    return (int)transactions.size();
}

// --- Core Operations ---

void BankAccount::depositMoney(double money) {
    if (!validateAmount(money)) {
        cout << "\t[ERROR] Invalid deposit amount. Must be greater than 0.\n";
        return;
    }
    balance += money;
    saveTransaction("DEPOSIT", money);
    cout << fixed << setprecision(2);
    cout << "\t[OK] Deposit successful. New Balance: " << balance << endl;
}

void BankAccount::withdrawMoney(double taken) {
    if (!validateAmount(taken)) {
        cout << "\t[ERROR] Invalid withdrawal amount.\n";
        return;
    }
    if (taken > balance) {
        cout << "\t[ERROR] Insufficient balance. Current balance: " << balance << endl;
        return;
    }
    balance -= taken;
    saveTransaction("WITHDRAW", taken);
    cout << fixed << setprecision(2);
    cout << "\t[OK] Withdrawal successful. New Balance: " << balance << endl;
}

bool BankAccount::transferTo(BankAccount& target, double amount) {
    if (!validateAmount(amount)) {
        cout << "\t[ERROR] Invalid transfer amount.\n";
        return false;
    }
    if (amount > balance) {
        cout << "\t[ERROR] Insufficient balance for transfer.\n";
        return false;
    }
    balance        -= amount;
    target.balance += amount;
    saveTransaction("TRANSFER OUT to Acc#" + to_string(target.getAccountNum()), amount);
    target.saveTransaction("TRANSFER IN from Acc#" + to_string(accountNum), amount);
    cout << fixed << setprecision(2);
    cout << "\t[OK] Transfer of " << amount << " to account "
         << target.getAccountNum() << " successful.\n";
    return true;
}

// --- Transaction & Display ---

void BankAccount::saveTransaction(const string& transactionType, double money) {
    time_t now;
    time(&now);
    string timeStr = ctime(&now);
    // Remove trailing newline from ctime
    if (!timeStr.empty() && timeStr.back() == '\n')
        timeStr.pop_back();

    ostringstream oss;
    oss << fixed << setprecision(2);
    oss << "Time: " << timeStr
        << " | Type: "    << transactionType
        << " | Amount: "  << money
        << " | Balance: " << balance;
    transactions.push_back(oss.str());
}

void BankAccount::displayTransactions() const {
    cout << "\n\t\t=========== Transaction History ===========\n";
    cout << "\t\tAccount Number : " << accountNum << "\n";
    cout << "\t\tAccount Holder : " << name       << "\n";
    cout << "\t\t-------------------------------------------\n";
    if (transactions.empty()) {
        cout << "\t\tNo transactions found.\n";
    } else {
        for (int i = 0; i < (int)transactions.size(); i++) {
            cout << "\t\t[" << i + 1 << "] " << transactions[i] << "\n";
        }
    }
    cout << "\t\t===========================================\n";
}

void BankAccount::displayAccountInfo() const {
    cout << fixed << setprecision(2);
    cout << "\n\t\t*************** Account Info ***************\n";
    cout << "\t\t  Name           : " << name           << "\n";
    cout << "\t\t  Account Number : " << accountNum      << "\n";
    cout << "\t\t  Account Type   : " << accountType     << "\n";
    cout << "\t\t  Balance        : " << balance         << "\n";
    cout << "\t\t  Transactions   : " << transactions.size() << "\n";
    cout << "\t\t********************************************\n";
}

// --- Utility ---

bool BankAccount::validateAmount(double amount) const {
    return amount > 0;
}

string BankAccount::getSummary() const {
    ostringstream oss;
    oss << fixed << setprecision(2);
    oss << "Acc#" << accountNum
        << " | " << name
        << " | " << accountType
        << " | Balance: " << balance;
    return oss.str();
}


// ============================================================
//  BankManagement  –  METHOD IMPLEMENTATIONS
// ============================================================

// --- Account Management ---

void BankManagement::addAccount(const string& name, int accountNum,
                                 double balance, const string& type) {
    if (searchAccount(accountNum) >= 0) {
        cout << "\t[ERROR] Account number " << accountNum << " already exists.\n";
        return;
    }
    accounts.push_back(BankAccount(name, accountNum, balance, type));
    cout << "\t[OK] Account created successfully.\n";
}

void BankManagement::removeAccount(int accountNum) {
    int idx = searchAccount(accountNum);
    if (idx < 0) {
        cout << "\t[ERROR] Account not found.\n";
        return;
    }
    accounts.erase(accounts.begin() + idx);
    cout << "\t[OK] Account " << accountNum << " removed.\n";
}

void BankManagement::showAccount(int index) const {
    if (index < 0 || index >= (int)accounts.size()) {
        cout << "\t[ERROR] Invalid account index.\n";
        return;
    }
    accounts[index].displayAccountInfo();
}

void BankManagement::showAllAccounts() const {
    if (accounts.empty()) {
        cout << "\t No accounts registered yet.\n";
        return;
    }
    cout << "\n\t\t========== All Account Holders ==========\n";
    for (int i = 0; i < (int)accounts.size(); i++) {
        cout << "\t\t[" << i + 1 << "] " << accounts[i].getSummary() << "\n";
    }
    cout << "\t\t=========================================\n";
}

void BankManagement::showAccountSummary() const {
    cout << "\n\t\t---------- Account Summary ----------\n";
    cout << "\t\t  Total Accounts : " << accounts.size()     << "\n";
    cout << fixed << setprecision(2);
    cout << "\t\t  Total Assets   : " << getTotalAssets()    << "\n";
    cout << "\t\t-------------------------------------\n";
}

// --- Search / Lookup ---

int BankManagement::searchAccount(int accountNum) const {
    for (int i = 0; i < (int)accounts.size(); i++) {
        if (accounts[i].getAccountNum() == accountNum)
            return i;
    }
    return -1;
}

BankAccount* BankManagement::findAccount(int accountNum) {
    int idx = searchAccount(accountNum);
    if (idx >= 0)
        return &accounts[idx];
    return nullptr;
}

// --- Statistics ---

double BankManagement::getTotalAssets() const {
    double total = 0;
    for (const auto& acc : accounts)
        total += acc.getBalance();
    return total;
}

int BankManagement::getTotalAccounts() const {
    return (int)accounts.size();
}

void BankManagement::displayStatistics() const {
    cout << fixed << setprecision(2);
    cout << "\n\t\t========== Bank Statistics ==========\n";
    cout << "\t\t  Total Accounts : " << getTotalAccounts() << "\n";
    cout << "\t\t  Total Assets   : " << getTotalAssets()   << "\n";

    if (!accounts.empty()) {
        double maxBal = accounts[0].getBalance();
        double minBal = accounts[0].getBalance();
        string maxName = accounts[0].getName();
        string minName = accounts[0].getName();

        for (const auto& acc : accounts) {
            if (acc.getBalance() > maxBal) { maxBal = acc.getBalance(); maxName = acc.getName(); }
            if (acc.getBalance() < minBal) { minBal = acc.getBalance(); minName = acc.getName(); }
        }
        cout << "\t\t  Highest Balance: " << maxBal << " (" << maxName << ")\n";
        cout << "\t\t  Lowest  Balance: " << minBal << " (" << minName << ")\n";
    }
    cout << "\t\t=====================================\n";
}

// --- Private Menu Handlers ---

void BankManagement::handleCreateAccount() {
    string name, type;
    int    accountNum;
    double balance;

    cout << "\t\tEnter Name         : "; cin >> name;
    cout << "\t\tEnter Account No.  : "; cin >> accountNum;
    cout << "\t\tEnter Initial Bal. : "; cin >> balance;
    cout << "\t\tAccount Type (Savings/Current): "; cin >> type;

    addAccount(name, accountNum, balance, type);
}

void BankManagement::handleShowAll() {
    showAllAccounts();
    showAccountSummary();
}

void BankManagement::handleSearch() {
    int num;
    cout << "\t\tEnter Account Number: "; cin >> num;
    int idx = searchAccount(num);
    if (idx >= 0)
        showAccount(idx);
    else
        cout << "\t[ERROR] Account not found.\n";
}

void BankManagement::handleDeposit() {
    int    num;
    double money;
    cout << "\t\tEnter Account Number  : "; cin >> num;
    BankAccount* acc = findAccount(num);
    if (!acc) { cout << "\t[ERROR] Account not found.\n"; return; }
    cout << "\t\tEnter Amount to Deposit: "; cin >> money;
    acc->depositMoney(money);
}

void BankManagement::handleWithdraw() {
    int    num;
    double money;
    cout << "\t\tEnter Account Number    : "; cin >> num;
    BankAccount* acc = findAccount(num);
    if (!acc) { cout << "\t[ERROR] Account not found.\n"; return; }
    cout << "\t\tEnter Amount to Withdraw: "; cin >> money;
    acc->withdrawMoney(money);
}

void BankManagement::handleTransfer() {
    int    fromNum, toNum;
    double amount;
    cout << "\t\tEnter Source Account No.      : "; cin >> fromNum;
    cout << "\t\tEnter Destination Account No. : "; cin >> toNum;
    BankAccount* from = findAccount(fromNum);
    BankAccount* to   = findAccount(toNum);
    if (!from || !to) { cout << "\t[ERROR] One or both accounts not found.\n"; return; }
    cout << "\t\tEnter Amount to Transfer: "; cin >> amount;
    from->transferTo(*to, amount);
}

void BankManagement::handleDisplayTransactions() {
    int num;
    cout << "\t\tEnter Account Number: "; cin >> num;
    BankAccount* acc = findAccount(num);
    if (!acc) { cout << "\t[ERROR] Account not found.\n"; return; }
    acc->displayTransactions();
}

void BankManagement::handleModifyAccount() {
    int num;
    cout << "\t\tEnter Account Number to Modify: "; cin >> num;
    BankAccount* acc = findAccount(num);
    if (!acc) { cout << "\t[ERROR] Account not found.\n"; return; }

    cout << "\t\tCurrent Name: " << acc->getName() << "\n";
    cout << "\t\tEnter New Name (or press Enter to keep): ";
    string newName;
    cin.ignore();
    getline(cin, newName);
    if (!newName.empty())
        acc->setName(newName);

    cout << "\t\tCurrent Type: " << acc->getAccountType() << "\n";
    cout << "\t\tEnter New Account Type (or press Enter to keep): ";
    string newType;
    getline(cin, newType);
    if (!newType.empty())
        acc->setAccountType(newType);

    cout << "\t[OK] Account updated.\n";
    acc->displayAccountInfo();
}

// --- Public Menu Interface ---

void BankManagement::showMainMenu() const {
    cout << "\n\t\t========================================\n";
    cout << "\t\t      BANK MANAGEMENT SYSTEM            \n";
    cout << "\t\t========================================\n";
    cout << "\t\t  1. Create New Account                 \n";
    cout << "\t\t  2. Show All Accounts                  \n";
    cout << "\t\t  3. Search Account                     \n";
    cout << "\t\t  4. Deposit Money                      \n";
    cout << "\t\t  5. Withdraw Money                     \n";
    cout << "\t\t  6. Transfer Money                     \n";
    cout << "\t\t  7. Display Transactions               \n";
    cout << "\t\t  8. Modify Account                     \n";
    cout << "\t\t  9. Remove Account                     \n";
    cout << "\t\t 10. Display Bank Statistics            \n";
    cout << "\t\t  0. Exit                               \n";
    cout << "\t\t========================================\n";
    cout << "\t\t Enter your choice: ";
}

void BankManagement::runMenuLoop() {
    int  choice;
    char option = 'Y';

    do {
        system(CLEAR_SCREEN);
        showMainMenu();
        cin >> choice;

        switch (choice) {
            case 1:  handleCreateAccount();       break;
            case 2:  handleShowAll();             break;
            case 3:  handleSearch();              break;
            case 4:  handleDeposit();             break;
            case 5:  handleWithdraw();            break;
            case 6:  handleTransfer();            break;
            case 7:  handleDisplayTransactions(); break;
            case 8:  handleModifyAccount();       break;
            case 9: {
                int num;
                cout << "\t\tEnter Account Number to Remove: "; cin >> num;
                removeAccount(num);
                break;
            }
            case 10: displayStatistics();         break;
            case 0:
                cout << "\t\tThank you for using Bank Management System. Goodbye!\n";
                return;
            default:
                cout << "\t[ERROR] Invalid choice. Please try again.\n";
        }

        if (choice != 0) {
            cout << "\n\t\tDo you want to continue? [Y/N]: ";
            cin >> option;
        }

    } while (option == 'Y' || option == 'y');

    cout << "\t\tThank you for using Bank Management System. Goodbye!\n";
}


// ============================================================
//  MAIN FUNCTION  –  Hanya membuat objek dan memanggil method
// ============================================================

int main() {
    BankManagement bank;
    bank.runMenuLoop();
    return 0;
}
