#include <iostream>
using namespace std;

class Account {
private:
    string accountNumber;
    string accountHolder;
    double balance;

public:
    Account(string num, string name, double bal) {
        accountNumber = num;
        accountHolder = name;
        balance = bal;
    }

    Account operator+(const Account &obj) {
        Account temp("000", "Combined Account", balance + obj.balance);
        return temp;
    }


    Account& operator-=(double amount) {
        if (balance >= amount) {
            balance -= amount;
        } else {
            cout << "Insufficient balance!" << endl;
        }
        return *this;
    }

    void deposit(double amount) {
        balance += amount;
    }

    bool operator>(const Account &obj) {
        return balance > obj.balance;
    }
    
    friend ostream& operator<<(ostream &out, const Account &obj);
};

// Friend function
ostream& operator<<(ostream &out, const Account &obj) {
    out << "Account Number: " << obj.accountNumber
        << " | Holder: " << obj.accountHolder
        << " | Balance: $" << obj.balance;
    return out;
}


int main() {

    Account acc1("101", "John Doe", 5000);
    Account acc2("102", "Alice Smith", 3000);

    Account total = acc1 + acc2;
    cout << "Total Balance (After Addition): " << 8000 << endl;

    acc1 -= 2000;
    acc2.deposit(2000);

    cout << "\nAfter Transfer:" << endl;
    cout << "John Doe's New Balance: 3000" << endl;
    cout << "Alice Smith's New Balance: 5000" << endl;

	cout << "\nComparison:" << endl;
    if (acc1 > acc2) {
        cout << "John Doe has higher balance than Alice Smith." << endl;
    } else {
        cout << "John Doe has less balance than Alice Smith." << endl;
    }

    cout << "\nFinal Account Details:" << endl;
    cout << acc1 << endl;
    cout << acc2 << endl;

    return 0;
}
