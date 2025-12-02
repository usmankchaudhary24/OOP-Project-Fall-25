#define _CRT_SECURE_NO_WARNINGS
#ifndef ACCOUNT_H
#define ACCOUNT_H

#include <iostream>
#include <string>
#include <ctime>
#include "Transaction.h"

using namespace std;

class Account
{
private:
    string accountID;
    string accountType;
    double balance;
    double dailyWithdrawalLimit;
    string cardNumber;
    int cardPIN;
    bool isFrozen;
    int failedPINAttempts;
    bool isFraudulent;
    Transaction* transactions[10];
    int transactionCount;

    void recordTransaction(string type, double amount, string receiverID = "")
    {
        string tid = accountID + "_" + to_string(transactionCount + 1);
        time_t now = time(0);
        tm* ltm = localtime(&now);
        string dateTime = "";
        dateTime += to_string(1900 + ltm->tm_year) + "-";
        int month = 1 + ltm->tm_mon;
        if (month < 10)
        {
            dateTime += "0";
        }
        dateTime += to_string(month) + "-";
        int day = ltm->tm_mday;
        if (day < 10)
        {
            dateTime += "0";
        }
        dateTime += to_string(day) + " ";
        int hour = ltm->tm_hour;
        if (hour < 10)
        {
            dateTime += "0";
        }
        dateTime += to_string(hour) + ":";
        int min = ltm->tm_min;
        if (min < 10)
        {
            dateTime += "0";
        }
        dateTime += to_string(min);
        if (transactionCount >= 10)
        {
            delete transactions[0];
            for (int i = 0; i < 9; i++)
            {
                transactions[i] = transactions[i + 1];
            }
            transactionCount = 9;
        }
        transactions[transactionCount] = new Transaction(tid, accountID, receiverID, type, amount, dateTime, balance);
        transactionCount++;
    }

public:
    Account()
    {
        accountID = "";
        accountType = "";
        balance = 0.0;
        dailyWithdrawalLimit = 0.0;
        cardNumber = "";
        cardPIN = 0;
        isFrozen = false;
        failedPINAttempts = 0;
        isFraudulent = false;
        transactionCount = 0;
        for (int i = 0; i < 10; i++)
        {
            transactions[i] = nullptr;
        }
    }

    Account(string accID, string accType, double initialBalance, string cardNum, int pin)
    {
        accountID = accID;
        accountType = accType;
        balance = initialBalance;
        cardNumber = cardNum;
        cardPIN = pin;
        isFrozen = false;
        failedPINAttempts = 0;
        isFraudulent = false;
        transactionCount = 0;
        for (int i = 0; i < 10; i++)
        {
            transactions[i] = nullptr;
        }
        if (accountType == "Bronze")
        {
            dailyWithdrawalLimit = 100000;
        }
        else if (accountType == "Gold")
        {
            dailyWithdrawalLimit = 500000;
        }
        else
        {
            dailyWithdrawalLimit = 100000;
        }
    }

    ~Account()
    {
        for (int i = 0; i < transactionCount; i++)
        {
            if (transactions[i] != nullptr)
            {
                delete transactions[i];
            }
        }
    }

    string getAccountID() const
    {
        return accountID;
    }

    string getAccountType() const
    {
        return accountType;
    }

    double getBalance() const
    {
        return balance;
    }

    double getDailyLimit() const
    {
        return dailyWithdrawalLimit;
    }

    string getCardNumber() const
    {
        return cardNumber;
    }

    int getCardPIN() const
    {
        return cardPIN;
    }

    bool getFrozen() const
    {
        return isFrozen;
    }

    int getFailedAttempts() const
    {
        return failedPINAttempts;
    }

    bool getIsFraudulent() const
    {
        return isFraudulent;
    }

    void setFrozen(bool status)
    {
        isFrozen = status;
    }

    void setBalance(double bal)
    {
        balance = bal;
    }

    void setFraudulent(bool status)
    {
        isFraudulent = status;
    }

    void setAccountType(string type)
    {
        accountType = type;
        if (accountType == "Bronze")
        {
            dailyWithdrawalLimit = 100000;
        }
        else if (accountType == "Gold")
        {
            dailyWithdrawalLimit = 500000;
        }
    }

    bool verifyPIN(int enteredPIN)
    {
        if (enteredPIN == cardPIN)
        {
            failedPINAttempts = 0;
            return true;
        }
        else
        {
            failedPINAttempts++;
            cout << "Incorrect PIN! Attempt " << failedPINAttempts << " of 3." << endl;
            if (failedPINAttempts >= 3)
            {
                isFraudulent = true;
                isFrozen = true;
                cout << endl << "ALERT: Account marked as FRAUDULENT after 3 failed attempts!" << endl;
                cout << "Account has been FROZEN. Contact bank immediately." << endl;
            }
            return false;
        }
    }

    void resetFailedAttempts()
    {
        failedPINAttempts = 0;
        isFraudulent = false;
    }

    void deposit(double amount)
    {
        if (amount <= 0)
        {
            cout << "Invalid deposit amount." << endl;
            return;
        }
        double oldBalance = balance;
        balance += amount;
        recordTransaction("Deposit", amount);
        cout << "Deposit Successful. New Balance: " << balance << " PKR" << endl;
        if (oldBalance < 50000 && balance >= 50000 && accountType == "Bronze")
        {
            accountType = "Gold";
            dailyWithdrawalLimit = 500000;
            cout << "CONGRATULATIONS! Your account has been upgraded to GOLD!" << endl;
        }
    }

    bool withdraw(double amount)
    {
        if (isFrozen)
        {
            cout << "Account is frozen. Withdrawal denied." << endl;
            return false;
        }
        if (amount <= 0)
        {
            cout << "Invalid amount." << endl;
            return false;
        }
        if (amount > balance)
        {
            cout << "Insufficient Balance." << endl;
            return false;
        }
        if (amount > dailyWithdrawalLimit)
        {
            cout << "Daily withdrawal limit exceeded. Your limit: " << dailyWithdrawalLimit << " PKR" << endl;
            return false;
        }
        balance -= amount;
        recordTransaction("Withdrawal", amount);
        cout << "Withdrawal Successful. New Balance: " << balance << " PKR" << endl;
        if (balance < 50000 && accountType == "Gold")
        {
            accountType = "Bronze";
            dailyWithdrawalLimit = 100000;
            cout << "Your account has been downgraded to BRONZE due to low balance." << endl;
        }
        return true;
    }

    void displayAccountInfo() const
    {
        cout << endl << "--- Account Info ---" << endl;
        cout << "Account ID: " << accountID << endl;
        cout << "Account Type: " << accountType << endl;
        cout << "Balance: " << balance << " PKR" << endl;
        cout << "Daily Limit: " << dailyWithdrawalLimit << " PKR" << endl;
        cout << "Card Number: " << cardNumber << endl;
        cout << "Status: " << (isFrozen ? "Frozen" : "Active") << endl;
        if (isFraudulent)
        {
            cout << "FRAUDULENT ACCOUNT:  " << failedPINAttempts << " failed PIN attempts!" << endl;
        }
        cout << "" << endl;
    }

    void displayMiniStatement() const
    {
        cout << endl << "MINI STATEMENT: " << endl;
        cout << "Account: " << accountID << " (" << accountType << ")" << endl;
        cout << "Last 3 Transactions:" << endl;
        cout << "" << endl;
        if (transactionCount == 0)
        {
            cout << "No transactions found." << endl;
        }
        else
        {
            int start = (transactionCount >= 3) ? (transactionCount - 3) : 0;
            for (int i = start; i < transactionCount; i++)
            {
                if (transactions[i] != nullptr)
                {
                    transactions[i]->displayTransaction();
                }
            }
        }
        cout << endl << "Current Balance: " << balance << " PKR" << endl;
        cout << "" << endl;
    }
};

#endif
