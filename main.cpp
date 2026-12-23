#include <iostream>
#include <string>
#include <unordered_map>
#include "BankAccount.h"


bool programRunning = true; //program state
    
/*input variables*/
std::string name;
std::string mainSelect;
int optSelect;
double value;

/*Hashmap of accounts*/
std::unordered_map<std::string, double> accounts {{"Marcus Spear", 4000.25}, {"Kathleen Spear", 6250.02},
     {"Bill Spear", 250050.76}, {"Peach", 25}, {"Karen Spear", 55555.55}};

/**
 * function for selecting an existing account, creating a new one, or deleting existing one
 */
void initialSelection() {
    bool inMenu = true;

    while(inMenu){
        std::cout << "\n     Main Menu\n";
        std::cout << "1: Log into existing account\n2: Create new account\n3: Delete account\n4: Exit program\n";
        std::cin.clear();
    
        std::cout << "Enter your choice: ";
        std::cin >> mainSelect;

        if (mainSelect == "1") {
            do{
                std::cout << "Please enter your name: ";
                std::getline(std::cin >> std::ws, name);

                if(!accounts.contains(name)) std::cout<<"Account doesn't exist, try again\n";
            }while(!accounts.contains(name));

            inMenu = false; 
        }
        else if (mainSelect == "2") {
            std::cout << "Please enter your name: ";
            std::getline(std::cin >> std::ws, name);

            if(!accounts.contains(name)){ 
                accounts.emplace(name, 0.0);
                std::cout << "\nNew account created\n";
                inMenu = false; 
            }
            else{
               std::cout << "\nAccount already exists\n"; 
            }
                
        }
        else if (mainSelect == "3") {
            do{
                std::cout << "Please enter your name: ";
                std::getline(std::cin >> std::ws, name);

                if(!accounts.contains(name)) std::cout<<"Account doesn't exist, try again\n";
            }while(!accounts.contains(name));

            std::cout << "Are you sure you want to delete your account? (Y/y to confirm, press any key to exit): ";
            std::cin >> mainSelect;

            if(mainSelect == "y" || mainSelect == "Y") {
                accounts.erase(name);
                std::cout << "\nAccount removed\n";
            }
            else{
               std::cout << "\nBack to main menu\n"; 
            }

        }
        else if (mainSelect == "4"){
            programRunning = false;
            inMenu = false; 
            std::cout << "Successfully exited program \n";
        }
        else { std::cout << "Invalid choice try again\n"; }
    }    
}

/**
 * function for account options like deposit and withdrawal 
 */
void accountOptions() {    
    BankAccount acct(name, accounts[name]);
    std::cin.clear();

    std::cout << "Account for " << acct.owner();

    do{   
        std::cout << "\n\n     Options\n";
        std::cout << "1: Show balance \n";
        std::cout << "2: Deposit \n";
        std::cout << "3: Withdraw \n";
        std::cout << "4: Return to Account Selection \n";
        std::cout << "5: Exit Program \n";
        
        std::cout << "Enter your choice: ";
        std::cin >> optSelect;

        std::cin.clear();
        fflush(stdin);

        switch(optSelect){
            case 1: std::cout << "\nAccount balance: $" << acct.balance();
                break;
            case 2: 
                std::cout << "\nEnter amount to deposit: ";
                std::cin >> value;
                
                if (acct.deposit(value) == false) { 
                    std::cout << "\nInvalid input - Deposit unsuccessful\nBalance remains: $" << acct.balance();
                }
                else {
                    accounts[name] = acct.balance();
                    std::cout << "\nDeposit successful\nNew balance is: $" << acct.balance();                
                }
                break;
            case 3: 
                std::cout << "\nEnter amount to withdraw: ";
                std::cin >> value;
                
                if (acct.withdraw(value) == false) { 
                    std::cout << "\nInvalid input - Withdrawal unsuccessful\nBalance remains: $" << acct.balance();
                }
                else {
                    accounts[name] = acct.balance(); 
                    std::cout << "\nWithdrawal successful\nNew balance is: $" << acct.balance();
                    
                }

                break;
            case 4: 
                std::cout << "\nExited " << acct.owner() << "'s account\n\n";
                break;
            case 5: 
                std::cout << "\nExited " << acct.owner() << "'s account\n";
                std::cout << "Successfully exited program \n";
                programRunning = false;
                break;
            default: std::cout << "\nInvalid selection";
        }
    }while(optSelect < 4 || optSelect > 5);
}


int main() {
    std::cout << "***********Banking Program***********\n";
    
    while(programRunning){                 
        
        initialSelection();
        
        if(programRunning != false){
            accountOptions();
        }
    }

    return 0;
}

