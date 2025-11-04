#include <iostream>
#include <fstream>
#include <unordered_map>
#include <list>
using namespace std;

class Account {
public:
    int accNo;
    string name;
    double balance;

    Account(int accNo = 0, string name = "", double balance = 0.0) {
        this->accNo = accNo;
        this->name = name;
        this->balance = balance;
    }

    void display() const {
        cout << "---------------------------------\n";
        cout << "Account No : " << accNo << endl;
        cout << "Name       : " << name << endl;
        cout << "Balance    : " << balance << endl;
        cout << "---------------------------------\n";
    }
};

class Bank {
private:
    unordered_map<int, Account*> accountTable; // Fast search using account number
    list<Account*> accountList;                // Maintain all accounts for traversal

public:
    // Create new account
    void createAccount(int accNo, string name, double balance) {
        if (accountTable.count(accNo)) {
            cout << "Account already exists!\n";
            return;
        }
        Account* acc = new Account(accNo, name, balance);
        accountTable[accNo] = acc;
        accountList.push_back(acc);
        cout << "Account created successfully!\n";
    }

    // Deposit amount
    void deposit(int accNo, double amount) {
        if (accountTable.count(accNo)) {
            accountTable[accNo]->balance += amount;
            cout << " Deposit successful. New Balance = "
                 << accountTable[accNo]->balance << endl;
        } else {
            cout << "Account not found!\n";
        }
    }

    // Withdraw amount
    void withdraw(int accNo, double amount) {
        if (accountTable.count(accNo)) {
            if (accountTable[accNo]->balance >= amount) {
                accountTable[accNo]->balance -= amount;
                cout << " Withdrawal successful. New Balance = "
                     << accountTable[accNo]->balance << endl;
            } else {
                cout << " Insufficient balance!\n";
            }
        } else {
            cout << "Account not found!\n";
        }
    }

    // Display all accounts
    void displayAll() const {
        if (accountList.empty()) {
            cout << "No accounts to display.\n";
            return;
        }
        cout << "\n===== All Account Details =====\n";
        for (auto acc : accountList)
            acc->display();
    }

    // Search for an account
    void searchAccount(int accNo) const {
        if (accountTable.count(accNo)) {
            accountTable.at(accNo)->display();
        } else {
            cout << "Account not found!\n";
        }
    }

    // Delete account
    void deleteAccount(int accNo) {
        if (accountTable.count(accNo)) {
            Account* acc = accountTable[accNo];
            accountList.remove(acc);
            accountTable.erase(accNo);
            delete acc;
            cout << " Account deleted successfully!\n";
        } else {
            cout << "Account not found!\n";
        }
    }

    // Save data to file
    void saveToFile() {
        ofstream file("bank_data.txt");
        for (auto acc : accountList) {
            file << acc->accNo << " " << acc->name << " " << acc->balance << endl;
        }
        file.close();
        cout << " Data saved successfully.\n";
    }

    // Load data from file
    void loadFromFile() {
        ifstream file("bank_data.txt");
        if (!file)
            return; 
        int accNo;
        string name;
        double balance;
        while (file >> accNo >> name >> balance) {
            createAccount(accNo, name, balance);
        }
        file.close();
        cout << " Data loaded successfully.\n";
    }
};

int main() {
    Bank bank;
    bank.loadFromFile(); 

    int choice;
    do {
        cout << "\nBanking Management System\n";
        cout << "1. Create Account\n";
        cout << "2. Deposit Money\n";
        cout << "3. Withdraw Money\n";
        cout << "4. Search Account\n";
        cout << "5. Display All Accounts\n";
        cout << "6. Delete Account\n";
        cout << "7. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        int accNo;
        string name;
        double balance, amount;

        switch (choice) {
        case 1:
            cout << "Enter Account No: ";
            cin >> accNo;
            cout << "Enter Name: ";
            cin >> name;
            cout << "Enter Initial Balance: ";
            cin >> balance;
            bank.createAccount(accNo, name, balance);
            break;

        case 2:
            cout << "Enter Account No and Amount: ";
            cin >> accNo >> amount;
            bank.deposit(accNo, amount);
            break;

        case 3:
            cout << "Enter Account No and Amount: ";
            cin >> accNo >> amount;
            bank.withdraw(accNo, amount);
            break;

        case 4:
            cout << "Enter Account No to Search: ";
            cin >> accNo;
            bank.searchAccount(accNo);
            break;

        case 5:
            bank.displayAll();
            break;

        case 6:
            cout << "Enter Account No to Delete: ";
            cin >> accNo;
            bank.deleteAccount(accNo);
            break;

        case 7:
            bank.saveToFile();
            cout << "Thank you for using the system!\n";
            break;

        default:
            cout << "Invalid choice!\n";
        }
    } while (choice != 7);

    return 0;
}
