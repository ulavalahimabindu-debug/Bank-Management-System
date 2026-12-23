
#include <iostream>
#include <fstream>
#include <string>
using namespace std;

class BankAccount {
private:
    int accountNumber;
    string customerName;
    double balance;

public:
    BankAccount() {
        accountNumber = 0;
        customerName = "";
        balance = 0;
    }

    void createAccount() {
        cout << "Enter Account Number: ";
        cin >> accountNumber;

        cin.ignore();

        cout << "Enter Customer Name: ";
        getline(cin, customerName);

        cout << "Enter Initial Balance: ";
        cin >> balance;

        if (balance < 0) {
            cout << "Invalid balance!\n";
            return;
        }

        saveAccount();
        cout << "Account created successfully!\n";
    }

    void saveAccount() {
        ofstream file("accounts.txt", ios::app);

        file << accountNumber << "\n"
             << customerName << "\n"
             << balance << "\n";

        file.close();
    }

    void deposit() {
        int number;
        double amount;

        cout << "Enter Account Number: ";
        cin >> number;

        cout << "Enter Deposit Amount: ";
        cin >> amount;

        if (number != accountNumber) {
            cout << "Account not found!\n";
            return;
        }

        if (amount <= 0) {
            cout << "Invalid amount!\n";
            return;
        }

        balance += amount;
        updateFile();

        cout << "Deposit successful!\n";
        cout << "Current Balance: " << balance << "\n";
    }

    void withdraw() {
        int number;
        double amount;

        cout << "Enter Account Number: ";
        cin >> number;

        cout << "Enter Withdrawal Amount: ";
        cin >> amount;

        if (number != accountNumber) {
            cout << "Account not found!\n";
            return;
        }

        if (amount <= 0 || amount > balance) {
            cout << "Invalid amount or insufficient balance!\n";
            return;
        }

        balance -= amount;
        updateFile();

        cout << "Withdrawal successful!\n";
        cout << "Remaining Balance: " << balance << "\n";
    }

    void checkBalance() {
        int number;

        cout << "Enter Account Number: ";
        cin >> number;

        if (number == accountNumber) {
            cout << "\nAccount Holder: " << customerName;
            cout << "\nAccount Number: " << accountNumber;
            cout << "\nBalance: " << balance << "\n";
        } else {
            cout << "Account not found!\n";
        }
    }

    void updateFile() {
        ofstream file("accounts.txt");

        file << accountNumber << "\n"
             << customerName << "\n"
             << balance << "\n";

        file.close();
    }
};

int main() {
    BankAccount account;
    int choice;

    do {
        cout << "\n===== BANK MANAGEMENT SYSTEM =====\n";
        cout << "1. Create Account\n";
        cout << "2. Deposit Money\n";
        cout << "3. Withdraw Money\n";
        cout << "4. Check Balance\n";
        cout << "5. Exit\n";

        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                account.createAccount();
                break;

            case 2:
                account.deposit();
                break;

            case 3:
                account.withdraw();
                break;

            case 4:
                account.checkBalance();
                break;

            case 5:
                cout << "Thank you for using our bank!\n";
                break;

            default:
                cout << "Invalid choice!\n";
        }

    } while (choice != 5);

    return 0;
}
