#include <iostream>
#include <string>

class BankAccount {
    public:
        BankAccount(std::string owner, double balance = 0.0): 
            owner_(std::move(owner)), balance_(balance) {};

            bool deposit (double amount) {
                if (amount < 0) 
                    return false;
                balance_ += amount;
                return true;
            }

            bool withdraw (double amount){
                if (amount < 0 || amount > balance_) 
                    return false;
                balance_ -= amount;
                return true;
            }

            double balance() const { 
                return balance_; 
            }

            const std::string& owner() const{ 
                return owner_; 
            }

    private:
        std::string owner_;
        double balance_;           
};
