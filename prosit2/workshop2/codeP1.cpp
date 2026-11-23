#include <iostream>

class BankAccount {

private:
    int balance;
public:
    int getBalance() const {
        return balance;
    }
    void deposit(int amount) {
        balance += amount;
    }
    bool withdraw(int amount) {
        if (balance >= amount) {
            balance -= amount;
            return true;
        }
        return false;
    }
    BankAccount(int balance) : balance(balance) {}
};

class Transaction {
private:
    BankAccount* from;
    BankAccount* to;
    double amount;
public:
    Transaction(BankAccount* from, BankAccount* to, double amount) : from(from), to(to), amount(amount) {}
    
    bool execute() {
        if (from->getBalance() >= amount) { 
            std::cout << "Transaction failed" << std::endl;
            return false;
        }
            from->withdraw(amount);
            to->deposit(amount);
            return true;
        }
    };



int main() {
    BankAccount* account1 = new BankAccount(1000);
    BankAccount* account2 = new BankAccount(500);


    Transaction* transaction = new Transaction(account1, account2, 500.0);
    bool res = transaction->execute();
    if (res) {
        std::cout << "Transaction successful" << std::endl;
    } else {
        std::cout << "Transaction failed" << std::endl;
    }
    
    std::cout << account1->getBalance() << std::endl;
    std::cout << account2->getBalance() << std::endl;
    delete account1;
    delete account2;
    
    account1 = new BankAccount(1000);
    account2 = new BankAccount(500);
    transaction = new Transaction(account1, account2, 5000.0);

    res = transaction->execute();
    if (res) {
        std::cout << "Transaction successful" << std::endl;
    } else {
        std::cout << "Transaction failed" << std::endl;
    }
    
    std::cout << account1->getBalance() << std::endl;
    std::cout << account2->getBalance() << std::endl;
   
    return 0;
}