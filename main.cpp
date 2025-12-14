#include <iostream>
#include <string>
#include <fstream>
#include <vector>
using namespace std;
class bankAccount {
private:
    string bankName = "SBI";
    int bankCode;
    string accountHolderName;
    string accountNumber;
    string accountPassword;
    string AadhaarNumber;
    string email;
    string phoneNumber;
    float balance;
    vector<string> transactionHistory;
public:
    void savetoFile();
    void loadFromFile();
    void mainMenu();
    void createAccount();
    void loginBankAccount();
    void depositMoney();
    void withdrawMoney();
    void checkBalance();
    void accountDetails();
    void allTransactionHistory();
};
void bankAccount::savetoFile() {
    ofstream file(accountNumber + ".txt");
    if (file.is_open()) {
        file << accountHolderName << endl;
        file << accountNumber << endl;
        file << accountPassword << endl;
        file << AadhaarNumber << endl;
        file << email << endl;
        file << phoneNumber << endl;
        file << balance << endl;
        for (auto transaction : transactionHistory) {
            file << transaction << endl;
        }
        file.close();
    } else {
        cout << "Error opening file!" << endl;
    }
}
void bankAccount::loadFromFile() {
    ifstream file(accountNumber + ".txt");
    if (file.is_open()) {
        getline(file, accountHolderName);
        getline(file, accountNumber);
        getline(file, accountPassword);
        getline(file, AadhaarNumber);
        getline(file, email);
        getline(file, phoneNumber);
        file >> balance;
        file.ignore();
        string transaction;
        while (getline(file, transaction)) {
            transactionHistory.push_back(transaction);
        }
        file.close();
    } else {
        cout << "Error opening file!" << endl;
    }
}
void bankAccount::mainMenu() {
    int choice;
    do {
        cout << "-----------------------------" << endl;
        cout << " Enter 1 for Deposit Money " << endl;
        cout << " Enter 2 for Withdraw Money " << endl;
        cout << " Enter 3 for Check Balance " << endl;
        cout << " Enter 4 for Account Details " << endl;
        cout << " Enter 5 for All Transaction History " << endl;
        cout << " Enter 6 for Logout " << endl;
        cout << "--------------------------" << endl;
        cout << " Enter your choice: ";
        cin >> choice;
        cin.ignore();
        system("clear");
        switch (choice) {
            case 1:
                depositMoney();
                break;
            case 2:
                withdrawMoney();
                break;
            case 3:
                checkBalance();
                break;
            case 4:
                accountDetails();
                break;
            case 5:
                allTransactionHistory();
                break;
            case 6:
                cout << "Logged out...!" << endl;
                break;
            default:
                cout << "Invalid choice. Please try again." << endl;
        }
    } while (choice != 6);
}
void bankAccount::createAccount() {
    cout << "     Create Account    " << endl;
    cout << "--------------------" << endl;
    cout << "Enter Your Full Name   : ";
    getline(cin, accountHolderName);
    cout << "Enter Email Id         : ";
    getline(cin, email);
    cout << "Enter Phone Number     : ";
    getline(cin, phoneNumber);
    cout << "Enter Aadhaar Number   : ";
    getline(cin, AadhaarNumber);
    cout << "Enter Account Password : ";
    getline(cin, accountPassword);
    cout << "---------------------" << endl;
    balance = 500.0;
    ifstream file("SBI.txt");
    if (!file.is_open()) {
        ofstream createFile("SBI.txt");
        if (createFile.is_open()) {
            createFile << 1001;
            createFile.close();
        } else {
            cout << "Failed to create SBI.txt!" << endl;
            return;
        }
        file.open("SBI.txt");
    }
    file >> bankCode;
    file.close();
    ofstream output("SBI.txt");
    if (output.is_open()) {
        output << bankCode + 1;
        output.close();
    } else {
        cout << "Error opening SBI.txt for writing!" << endl;
        return;
    }
    accountNumber = bankName + to_string(bankCode + 1);
    transactionHistory.push_back("Deposit :- " + to_string(balance));
    cout << "Account Created Successfully!" << endl;
    cout << "Account Number   : " << accountNumber << endl;
    cout << "Account Password : " << accountPassword << endl;
    cout << "Minimum Balance  : 500.0" << endl;
    cout << "---------------------" << endl;
    savetoFile();
}
void bankAccount::loginBankAccount() {
    string enteredAccountNumber;
    string enteredPassword;
    cout << "     Login Account     " << endl;
    cout << "-----------------------" << endl;
    cout << "Enter Account Number   : ";
    getline(cin, enteredAccountNumber);
    accountNumber = enteredAccountNumber;
    ifstream file(enteredAccountNumber + ".txt");
    if (file.is_open()) {
        loadFromFile();
        cout << "Enter Account Password : ";
        getline(cin, enteredPassword);
        if (accountPassword == enteredPassword) {
            cout << "Login Successful!" << endl;
            mainMenu();
        } else {
            cout << "Invalid Password!" << endl;
        }

        
        file.close();
    } else {
        cout << "Account not found!" << endl;
    }
}
void bankAccount::depositMoney() {
    float amount;
    cout << "Enter Amount to Deposit : ";
    cin >> amount;
    cin.ignore();
    if (amount > 0) {
        balance += amount;
        transactionHistory.push_back("Deposit  :- " + to_string(amount));
        ofstream file(accountNumber + ".txt", ios::app);
        if (file.is_open()) {
            cout << "Deposit Successful!" << endl;
            file.close();
        } else {
            cout << "Deposit Not Successful!" << endl;
        }
    } else {
        cout << "Invalid Amount!" << endl;
    }
}
void bankAccount::withdrawMoney() {
    float amount;
    cout << "Enter Amount to Withdraw : ";
    cin >> amount;
    cin.ignore();
    if (amount > 0 && amount <= balance) {
        balance -= amount;
        transactionHistory.push_back("Withdraw :- " + to_string(amount));
        ofstream file(accountNumber + ".txt", ios::app);
        if (file.is_open()) {
            cout << "Withdraw Successful!" << endl;
            cout << "New Balance: " << balance << endl;
            file << "Withdraw :- " + to_string(amount) + "\n";
            file.close();
        } else {
            cout << "Withdraw Not Successful!" << endl;
        }
    } else {
        cout << "Invalid Amount!" << endl;
    }
}
void bankAccount::checkBalance() {
    cout << "Current Balance : " << balance << endl;
    cout << "-----------------------" << endl;
}
void bankAccount::accountDetails() {
    cout << "|   Account Details        |" << endl;
    cout << "|--------------------------|" << endl;
    cout << "Account Holder Name : " << accountHolderName << endl;
    cout << "Account Number      : " << accountNumber << endl;
    cout << "Aadhaar Number      : " << AadhaarNumber << endl;
    cout << "Email Id            : " << email << endl;
    cout << "Phone Number        : " << phoneNumber << endl;
    cout << "Minimum Balance     : " << balance << endl;
    cout << "--------------------------" << endl;
}
void bankAccount::allTransactionHistory() {
    cout << " Transaction History :- " << endl;
    cout << "---------------------------" << endl;
    cout << "Account Holder Name : " << accountHolderName << endl;
    cout << "Account Number      : " << accountNumber << endl;
    for (const auto& transaction : transactionHistory) {
        cout << transaction << endl;
    }
    cout << "--------------------------" << endl;
}
int main() {
    bankAccount account;
    int choice;
    do {
        cout << " Welcome to SBI" << endl;
        cout << "----------------------------------" << endl;
        cout << "1. Create Account" << endl;
        cout << "2. Login" << endl;
        cout << "3. Exit" << endl;
        cout << "Enter your choice: ";
        cin >> choice;
        cin.ignore();
        system("clear");
        switch (choice) {
            case 1:
                account.createAccount();
                break;
            case 2:
                account.loginBankAccount();
                break;
            case 3:
                cout << "Exiting..." << endl;
                break;
            default:
                cout << "Invalid choice. Please try again." << endl;
        }
    } while (choice != 3);
    return 0;
}
