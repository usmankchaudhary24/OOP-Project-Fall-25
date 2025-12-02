#define _CRT_SECURE_NO_WARNINGS
#ifndef USERCLIENT_H
#define USERCLIENT_H

#include "Person.h"
#include "Client.h"
#include "Account.h"
#include <iostream>
#include <string>
using namespace std;

class UserClient : public Person, public Client
{
private:
    string userID;
    Account* accounts[5];
    int accountCount;
    int currentAccountIndex;

public:
    UserClient() : Person(), Client()
    {
        userID = "";
        accountCount = 0;
        currentAccountIndex = -1;
        for (int i = 0; i < 5; i++)
        {
            accounts[i] = nullptr;
        }
    }

    UserClient(string id, string name, string addr, string ph, string cnic, string login, string pass, double limit) : Person(name, addr, ph, cnic), Client(login, pass, limit)
    {
        userID = id;
        accountCount = 0;
        currentAccountIndex = -1;
        for (int i = 0; i < 5; i++)
        {
            accounts[i] = nullptr;
        }
    }

    ~UserClient()
    {
        for (int i = 0; i < accountCount; i++)
        {
            if (accounts[i] != nullptr)
            {
                delete accounts[i];
            }
        }
    }

    void setUserID(string id)
    {
        userID = id;
    }

    string getUserID() const
    {
        return userID;
    }

    int getAccountCount() const
    {
        return accountCount;
    }

    Account* getAccount(int index)
    {
        if (index >= 0 && index < accountCount)
        {
            return accounts[index];
        }
        return nullptr;
    }

    bool addAccount(string accountID, string accountType, double initialBalance, string cardNum, int pin)
    {
        if (accountCount >= 5)
        {
            cout << "Maximum accounts limit (5) reached." << endl;
            return false;
        }
        accounts[accountCount] = new Account(accountID, accountType, initialBalance, cardNum, pin);
        accountCount++;
        cout << "Account created successfully! Type: " << accountType << endl;
        return true;
    }

    bool selectAccountByCard(string cardNum, int pin)
    {
        for (int i = 0; i < accountCount; i++)
        {
            if (accounts[i]->getCardNumber() == cardNum)
            {
                if (accounts[i]->getCardPIN() == pin)
                {
                    currentAccountIndex = i;
                    cout << "Card verified. Account Type: " << accounts[i]->getAccountType() << " | Balance: " << accounts[i]->getBalance() << " PKR" << endl;
                    return true;
                }
                else
                {
                    cout << "Incorrect PIN." << endl;
                    return false;
                }
            }
        }
        cout << "Card not found." << endl;
        return false;
    }

    void displayAllAccounts() const
    {
        cout << endl << "YOUR ACCOUNTS: " << endl;
        if (accountCount == 0)
        {
            cout << "No accounts found." << endl;
            return;
        }
        for (int i = 0; i < accountCount; i++)
        {
            cout << endl << "[" << (i + 1) << "] ";
            accounts[i]->displayAccountInfo();
        }
        cout << "" << endl;
    }

    Account* getCurrentAccount()
    {
        if (currentAccountIndex >= 0 && currentAccountIndex < accountCount)
        {
            return accounts[currentAccountIndex];
        }
        return nullptr;
    }

    string getCardNumber() const
    {
        if (currentAccountIndex >= 0 && currentAccountIndex < accountCount)
        {
            return accounts[currentAccountIndex]->getCardNumber();
        }
        return "";
    }

    int getCardPIN() const
    {
        if (currentAccountIndex >= 0 && currentAccountIndex < accountCount)
        {
            return accounts[currentAccountIndex]->getCardPIN();
        }
        return 0;
    }

    string getAccountType() const override
    {
        if (currentAccountIndex >= 0 && currentAccountIndex < accountCount)
        {
            return accounts[currentAccountIndex]->getAccountType();
        }
        return "None";
    }

    double getBalance() const override
    {
        if (currentAccountIndex >= 0 && currentAccountIndex < accountCount)
        {
            return accounts[currentAccountIndex]->getBalance();
        }
        return 0.0;
    }

    double getDailyLimit() const override
    {
        if (currentAccountIndex >= 0 && currentAccountIndex < accountCount)
        {
            return accounts[currentAccountIndex]->getDailyLimit();
        }
        return 0.0;
    }

    void deposit(double amount) override
    {
        if (getCurrentAccount() != nullptr)
        {
            getCurrentAccount()->deposit(amount);
        }
        else
        {
            cout << "No account selected. Please select an account first." << endl;
        }
    }

    bool withdraw(double amount) override
    {
        if (getCurrentAccount() != nullptr)
        {
            return getCurrentAccount()->withdraw(amount);
        }
        else
        {
            cout << "No account selected. Please select an account first." << endl;
            return false;
        }
    }

    bool transfer(double amount, string receiverID) override
    {
        if (getCurrentAccount() == nullptr)
        {
            cout << "No account selected." << endl;
            return false;
        }
        if (getCurrentAccount()->withdraw(amount))
        {
            cout << "Transfer to " << receiverID << " initiated from account " << getCurrentAccount()->getAccountID() << "." << endl;
            return true;
        }
        return false;
    }

    void displayInfo() override
    {
        cout << endl << "USER CLIENT INFO: " << endl;
        cout << "User ID: " << userID << endl;
        cout << "Name: " << getFullName() << endl;
        cout << "Address: " << getAddress() << endl;
        cout << "Phone: " << getPhone() << endl;
        cout << "CNIC: " << getCNIC() << endl;
        cout << "Login ID: " << getLoginID() << endl;
        cout << "Total Accounts: " << accountCount << endl;
        if (currentAccountIndex >= 0)
        {
            cout << "Currently Selected: Account No" << (currentAccountIndex + 1) << endl;
        }
        else
        {
            cout << "No account currently selected." << endl;
        }
        displayAllAccounts();
        cout << "" << endl;
    }

    void displayMiniStatement()
    {
        if (getCurrentAccount() != nullptr)
        {
            getCurrentAccount()->displayMiniStatement();
        }
        else
        {
            cout << "No account selected. Please select an account first." << endl;
        }
    }
};

#endif
