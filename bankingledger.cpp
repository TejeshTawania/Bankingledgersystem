#include <iostream>
#include <vector>
#include <memory> 

using namespace std;


class DepositOnlyAccount {
public:
    
    virtual ~DepositOnlyAccount() = default; 
    virtual void deposit(double amount) = 0;
};


class WithdrawableAccount : public DepositOnlyAccount {
public:
    virtual ~WithdrawableAccount() override = default;
    virtual void withdraw(double amount) = 0;
};

class SavingAccount : public WithdrawableAccount {
private:
    double balance = 0.0; 

public:
    SavingAccount() = default;

    void deposit(double amount) override {
        balance += amount;
        cout << "Deposited: " << amount << " in Savings Account. New Balance: " << balance << endl;
    }

    void withdraw(double amount) override {
        if (balance >= amount) {
            balance -= amount;
            cout << "Withdrawn: " << amount << " from Savings Account. New Balance: " << balance << endl;
        } else {
            cout << "Insufficient funds in Savings Account!\n";
        }
    }
};

class CurrentAccount : public WithdrawableAccount {
private:
    double balance = 0.0;
    
public:
    CurrentAccount() = default;
    
    void deposit(double amount) override {
        balance += amount;
        cout << "Deposited: " << amount << " in Current Account. New Balance: " << balance << endl;
    }
    
    void withdraw(double amount) override {
        if (balance >= amount) {
            balance -= amount;
            cout << "Withdrawn: " << amount << " from Current Account. New Balance: " << balance << endl;
        } else {
            cout << "Insufficient funds in Current Account!\n";
        }
    }
};

class FixedTermAccount : public DepositOnlyAccount {
private:
    double balance = 0.0;

public:
    FixedTermAccount() = default;

    void deposit(double amount) override {
        balance += amount;
        cout << "Deposited: " << amount << " in Fixed Term Account. New Balance: " << balance << endl;
    }
};

class BankClient {
private:
    vector<shared_ptr<WithdrawableAccount>> withdrawableAccounts;
    vector<shared_ptr<DepositOnlyAccount>> depositOnlyAccounts;

public:
    BankClient(vector<shared_ptr<WithdrawableAccount>> withdrawable, 
               vector<shared_ptr<DepositOnlyAccount>> depositOnly) 
        : withdrawableAccounts(move(withdrawable)), depositOnlyAccounts(move(depositOnly)) {}

    void processTransactions() {
        for (const auto& acc : withdrawableAccounts) {
            acc->deposit(1000);
            acc->withdraw(500); 
        }
        for (const auto& acc : depositOnlyAccounts) {
            acc->deposit(5000);
        }
    }
};

int main() {
    
    vector<shared_ptr<WithdrawableAccount>> withdrawableAccounts;
    withdrawableAccounts.push_back(make_shared<SavingAccount>());
    withdrawableAccounts.push_back(make_shared<CurrentAccount>());

    vector<shared_ptr<DepositOnlyAccount>> depositOnlyAccounts;
    depositOnlyAccounts.push_back(make_shared<FixedTermAccount>());

    
    BankClient client(withdrawableAccounts, depositOnlyAccounts);
    client.processTransactions();

    return 0;
}