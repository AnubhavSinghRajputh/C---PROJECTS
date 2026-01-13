/* PROJECT ON BANKING MANAGEMENT SYSTEM*/

/* ANUBHAV SINGH RAJPUT FINANCE CORPORATIONS */




#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <iomanip>
#include <algorithm>
#include <ctime>
#include <cctype>
#include <limits>

using namespace std;


class Account {
public:
    string accountNo, holderName, type;  // Current/Savings
    double balance = 0.0;
    vector<string> transactions;  // Timestamped logs

    Account(string no, string name, string t, double bal = 0.0) 
        : accountNo(no), holderName(name), type(t), balance(bal) {
        addTransaction("Account created", bal);
    }

    void deposit(double amount) {
        if (amount > 0) {
            balance += amount;
            addTransaction("Deposited +" + to_string(amount), balance);
        }
    }

    bool withdraw(double amount) {
        if (amount > 0 && amount <= balance) {
            balance -= amount;
            addTransaction("Withdrew -" + to_string(amount), balance);
            return true;
        }
        return false;
    }

    bool transferTo(Account& to, double amount) {
        if (withdraw(amount)) {
            to.deposit(amount);
            addTransaction("Transferred -" + to_string(amount) + " to " + to.accountNo, balance);
            to.addTransaction("Received +" + to_string(amount) + " from " + accountNo, to.balance);
            return true;
        }
        return false;
    }

    void addTransaction(string desc, double newBal) {
        time_t now = time(0);
        char* dt = ctime(&now);
        dt[strlen(dt)-1] = '\0';  // Remove newline
        transactions.push_back(string(dt) + ": " + desc + " | Balance: Rs." + to_string(newBal));
    }

    string toString() const {
        return accountNo + "|" + holderName + "|" + type + "|" + to_string(balance);
    }
};

class Bank {
private:
    vector<Account> accounts;

    void loadAccounts() {
        ifstream file("accounts.txt");
        if (file.is_open()) {
            string line;
            while (getline(file, line)) {
                stringstream ss(line);
                string no, name, type; double bal;
                getline(ss, no, '|');
                getline(ss, name, '|');
                getline(ss, type, '|');
                ss >> bal;
                accounts.emplace_back(no, name, type, bal);
            }
            file.close();
        }
    }

    void saveAccounts() {
        ofstream file("accounts.txt");
        for (const auto& acc : accounts) {
            file << acc.toString() << endl;
        }
        file.close();
    }

    void saveTransactions() {
        ofstream file("transactions.txt");
        for (const auto& acc : accounts) {
            file << "Account: " << acc.accountNo << endl;
            for (const string& t : acc.transactions) {
                file << "  " << t << endl;
            }
            file << endl;
        }
        file.close();
    }

public:
    Bank() { loadAccounts(); }

    ~Bank() { 
        saveAccounts();
        saveTransactions();
    }

    string generateAccountNo() {
        srand(time(0));
        return "ACC" + to_string(100000 + rand() % 900000);
    }

    void createAccount() {
        string name, type;
        cout << "Enter ASR ACC holder name: ";
        cin.ignore();
        getline(cin, name);
        cout << "Account ASR ACC type (Current/Savings): ";
        getline(cin, type);
        string accNo = generateAccountNo();
        double initial;
        cout << "Initial deposit (Current>=1000, Savings>=500): ";
        cin >> initial;
        if ((type == "Current" && initial >= 1000) || (type == "Savings" && initial >= 500) || initial >= 1000) {
            accounts.emplace_back(accNo, name, type, initial);
            cout << "Account created: " << accNo << endl;
        } else {
            cout << "Minimum deposit not met!\n";
        }
    }

    Account* findAccount(const string& accNo) {
        auto it = find_if(accounts.begin(), accounts.end(), 
                          [&accNo](const Account& a){ return a.accountNo == accNo; });
        return (it != accounts.end()) ? &(*it) : nullptr;
    }

    void deposit() {
        string accNo;
        cout << "Enter ASR account no: ";
        cin >> accNo;
        Account* acc = findAccount(accNo);
        if (acc) {
            double amt;
            cout << "Deposit amount: ";
            cin >> amt;
            acc->deposit(amt);
            cout << "New balance is The Rupees: Rs." << fixed << setprecision(2) << acc->balance << endl;
        } else {
            cout << "Account data is not found on The server of ANUBHAV SINGH RAJPUT FINANCE CORPORATIONS!\n";
        }
    }

    void withdraw() {
        string accNo;
        cout << "Enter ASR account no: ";
        cin >> accNo;
        Account* acc = findAccount(accNo);
        if (acc) {
            double amt;
            cout << "Withdraw amount: ";
            cin >> amt;
            if (acc->withdraw(amt)) {
                cout << "New balance: Rs." << fixed << setprecision(2) << acc->balance << endl;
            } else {
                cout << "Insufficient balance!\n";
            }
        } else {
            cout << "Account data is not found on The server of ANUBHAV SINGH RAJPUT FINANCE CORPORATIONS!\n";
        }
    }

    void transfer() {
        string fromAcc, toAcc;
        cout << "From account no: ";
        cin >> fromAcc;
        cout << "To account no: ";
        cin >> toAcc;
        Account* from = findAccount(fromAcc);
        Account* to = findAccount(toAcc);
        if (from && to && from != to) {
            double amt;
            cout << "Transfer amount: ";
            cin >> amt;
            if (from->transferTo(*to, amt)) {
                cout << "Transfer successful!\n";
            } else {
                cout << "Transfer failed  From Your Bank Acc - insufficient balance!\n";
            }
        } else {
            cout << "Accounts invalid or same!\n";
        }
    }

    void balanceInquiry() {
        string accNo;
        cout << "Enter account no: ";
        cin >> accNo;
        Account* acc = findAccount(accNo);
        if (acc) {
            cout << "Balance: Rs." << fixed << setprecision(2) << acc->balance << endl;
        } else {
            cout << "Account data is not found on The server of ANUBHAV SINGH RAJPUT FINANCE CORPORATIONS!\n";
        }
    }

    void showAllAccounts() {
        if (accounts.empty()) {
            cout << "No ASR accounts Found oN The Server.\n";
            return;
        }
        cout << left << setw(12) << "Acc No" << setw(20) << "Name" << setw(10) << "Type" 
             << "Balance" << endl;
        cout << string(55, '-') << endl;
        for (const auto& acc : accounts) {
            cout << left << setw(12) << acc.accountNo << setw(20) << acc.holderName 
                 << setw(10) << acc.type << "Rs." << fixed << setprecision(2) << acc.balance << endl;
        }
    }

    void transactionHistory() {
        string accNo;
        cout << "Enter ASR account no: ";
        cin >> accNo;
        Account* acc = findAccount(accNo);
        if (acc) {
            cout << "\nRecent Transactions:\n";
            for (int i = acc->transactions.size() - 1; i >= 0 && i >= (int)acc->transactions.size() - 10; --i) {
                cout << acc->transactions[i] << endl;
            }
        } else {
            cout << "Account data is not found on The server of ANUBHAV SINGH RAJPUT FINANCE CORPORATIONS!\n";
        }
    }

    void searchAccount() {
        string keyword;
        cout << "Search by name/acc no: ";
        cin.ignore();
        getline(cin, keyword);
        bool found = false;
        for (const auto& acc : accounts) {
            if (acc.accountNo.find(keyword) != string::npos || 
                acc.holderName.find(keyword) != string::npos) {
                cout << "Acc: " << acc.accountNo << ", " << acc.holderName 
                     << " (" << acc.type << ") - Rs." << fixed << setprecision(2) << acc.balance << endl;
                found = true;
            }
        }
        if (!found) cout << "No match found.\n";
    }
};

int main() {
    Bank bank;
    int choice;

    cout << "=== WELCOME TO THE ANUBHAV SINGH RAJPUT FINANCE CORPORATIONS Banking Management System ===\n";

    while (true) {
        cout << "\n1. Create Account\n2. Deposit\n3. Withdraw\n4. Transfer\n";
        cout << "5. Balance Inquiry\n6. All Accounts\n7. Transaction History\n8. Search Account\n9. Exit\n";
        cout << "Choice: ";
        cin >> choice;

        switch (choice) {
            case 1: bank.createAccount(); break;
            case 2: bank.deposit(); break;
            case 3: bank.withdraw(); break;
            case 4: bank.transfer(); break;
            case 5: bank.balanceInquiry(); break;
            case 6: bank.showAllAccounts(); break;
            case 7: bank.transactionHistory(); break;
            case 8: bank.searchAccount(); break;
            case 9: cout << "Thank you for being a part of ANUBHAV SINGH RAJPUT FINANCE CORPORATIONS!\n"; return 0;
            default: cout << "Invalid choice!\n";
        }
    }
    return 0;
}
