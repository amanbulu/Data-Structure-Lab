//Lab 9

//ADIB ASHMAN BIN HAMIDI A25CS0172
//MOHAMAD SYAHMI HAIKAL BIN MOHD FAUZI A25CS0092


#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

class Account {
private:
    string accountName;
    string accountNumber;
    int accountType;
    float accountBalance;

public:
    // Default constructor
    Account() {
        accountName = "Unknown";
        accountNumber = "0000";
        accountType = 1;
        accountBalance = 0.0f;
    }

    // Parameterized constructor with default argument
    Account(string name, string number, int type,
            float balance = 0.0f) {
        accountName = name;
        accountNumber = number;
        accountType = type;
        accountBalance = balance;
    }

    // Return account balance
    float getBalance() {
        return accountBalance;
    }

    // Deposit money
    void deposit(float amount) {
        if (amount > 0) {
            accountBalance += amount;
            cout << "Deposit successful.\n";
        } else {
            cout << "Invalid deposit amount.\n";
        }
    }

    // Withdraw money
    void withdraw(float amount) {
        if (amount <= 0) {
            cout << "Invalid withdrawal amount.\n";
        } else if (amount > accountBalance) {
            cout << "Insufficient balance.\n";
        } else {
            accountBalance -= amount;
            cout << "Withdrawal successful.\n";
        }
    }

    // Display account details
    void printDetail() {
        cout << "\nAccount Name    : " << accountName << endl;
        cout << "Account Number  : " << accountNumber << endl;
        cout << "Account Type    : "
             << (accountType == 1 ? "Savings" : "Current")
             << endl;
        cout << fixed << setprecision(2);
        cout << "Account Balance : RM "
             << accountBalance << endl;
    }

    // Transfer money to another account
    void transfer(Account &recipient, float amount) {
        if (amount <= 0) {
            cout << "Invalid transfer amount.\n";
        } else if (amount > accountBalance) {
            cout << "Insufficient balance for transfer.\n";
        } else {
            accountBalance -= amount;
            recipient.accountBalance += amount;
            cout << "Transfer successful.\n";
        }
    }
};

int main() {
    Account accounts[10] = {
        Account("Ali", "1001", 1, 1000.00f),
        Account("Abu", "1002", 2, 1500.00f),
        Account("Siti", "1003", 1, 2000.00f)
    };

    int choice;
    int accountIndex;
    int recipientIndex;
    float amount;

    do {
        cout << "\n===== ACCOUNT MANAGEMENT =====\n";
        cout << "1. Display All Accounts\n";
        cout << "2. Deposit Money\n";
        cout << "3. Withdraw Money\n";
        cout << "4. Balance Enquiry\n";
        cout << "5. Transfer Money\n";
        cout << "6. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            for (int i = 0; i < 3; i++) {
                cout << "\nAccount " << i + 1;
                accounts[i].printDetail();
            }
            break;

        case 2:
            cout << "Enter account index (1-3): ";
            cin >> accountIndex;

            if (accountIndex >= 1 && accountIndex <= 3) {
                cout << "Enter deposit amount (RM): ";
                cin >> amount;
                accounts[accountIndex - 1].deposit(amount);
            } else {
                cout << "Invalid account index.\n";
            }
            break;

        case 3:
            cout << "Enter account index (1-3): ";
            cin >> accountIndex;

            if (accountIndex >= 1 && accountIndex <= 3) {
                cout << "Enter withdrawal amount (RM): ";
                cin >> amount;
                accounts[accountIndex - 1].withdraw(amount);
            } else {
                cout << "Invalid account index.\n";
            }
            break;

        case 4:
            cout << "Enter account index (1-3): ";
            cin >> accountIndex;

            if (accountIndex >= 1 && accountIndex <= 3) {
                accounts[accountIndex - 1].printDetail();
            } else {
                cout << "Invalid account index.\n";
            }
            break;

        case 5:
            cout << "Enter sender account index (1-3): ";
            cin >> accountIndex;

            cout << "Enter recipient account index (1-3): ";
            cin >> recipientIndex;

            if (accountIndex < 1 || accountIndex > 3 ||
                recipientIndex < 1 || recipientIndex > 3) {
                cout << "Invalid account index.\n";
            } else if (accountIndex == recipientIndex) {
                cout << "Cannot transfer to the same account.\n";
            } else {
                cout << "Enter transfer amount (RM): ";
                cin >> amount;

                accounts[accountIndex - 1].transfer(
                    accounts[recipientIndex - 1], amount
                );
            }
            break;

        case 6:
            cout << "Exiting program. Goodbye!\n";
            break;

        default:
            cout << "Invalid choice. Please try again.\n";
        }

    } while (choice != 6);

    return 0;
}
