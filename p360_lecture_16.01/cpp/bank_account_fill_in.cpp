// bank_account_fill_in.cpp -- Fill In the Missing Code (Lecture 16.01)
// Write the body of printSummary where it says YOUR CODE HERE.
#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

class BankAccount
{
private:
    string owner = "Unknown";
    double balance = 0.0;

public:
    void   setOwner(string name)   { if (!name.empty()) owner = name; }
    bool   deposit(double amount);
    string getOwner() const        { return owner; }
    double getBalance() const      { return balance; }
    void   printSummary() const;
};

int main()
{
    cout << fixed << setprecision(2);

    BankAccount a;
    BankAccount b;
    a.setOwner("Alice");
    a.deposit(1200.00);
    b.setOwner("Bob");
    b.deposit(850.50);

    if (!b.deposit(-40.00))
    {
        cout << "Deposit rejected: amount must be positive" << endl << endl;
    }

    a.printSummary();
    cout << endl;
    b.printSummary();
    return 0;
}

// Add a positive amount; reject anything else
bool BankAccount::deposit(double amount)
{
    if (amount <= 0)
    {
        return false;
    }
    balance += amount;
    return true;
}

// Display the account
void BankAccount::printSummary() const
{
    // === YOUR CODE HERE ===
    // Print: Account: [owner]
    // Print: Balance: $[balance]
    // Print: After a $500 deposit: $[balance + 500]
    // ======================
}
