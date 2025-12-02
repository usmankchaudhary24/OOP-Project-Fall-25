#define _CRT_SECURE_NO_WARNINGS
#ifndef TRANSACTION_H
#define TRANSACTION_H

#include <iostream>
#include <string>
using namespace std;

class Transaction
{
private:
    string transactionID;
    string senderID;
    string receiverID;
    string type;
    double amount;
    string dateTime;
    double remainingBalance;

public:
    Transaction()
    {
        transactionID = "";
        senderID = "";
        receiverID = "";
        type = "";
        amount = 0;
        dateTime = "";
        remainingBalance = 0;
    }

    Transaction(string tid, string sender, string receiver, string t, double amt, string dt, double remBal)
    {
        transactionID = tid;
        senderID = sender;
        receiverID = receiver;
        type = t;
        amount = amt;
        dateTime = dt;
        remainingBalance = remBal;
    }

    void setTransactionID(string id)
    {
        transactionID = id;
    }

    void setSenderID(string s)
    {
        senderID = s;
    }

    void setReceiverID(string r)
    {
        receiverID = r;
    }

    void setType(string t)
    {
        type = t;
    }

    void setAmount(double a)
    {
        amount = a;
    }

    void setDateTime(string dt)
    {
        dateTime = dt;
    }

    void setRemainingBalance(double b)
    {
        remainingBalance = b;
    }

    string getTransactionID() const
    {
        return transactionID;
    }

    string getSenderID() const
    {
        return senderID;
    }

    string getReceiverID() const
    {
        return receiverID;
    }

    string getType() const
    {
        return type;
    }

    double getAmount() const
    {
        return amount;
    }

    string getDateTime() const
    {
        return dateTime;
    }

    double getRemainingBalance() const
    {
        return remainingBalance;
    }

    void displayTransaction() const
    {
        cout << endl << "Transaction Details: " << endl;
        cout << "Transaction ID: " << transactionID << endl;
        cout << "Type: " << type << endl;
        cout << "Sender: " << senderID << endl;
        if (receiverID != "")
        {
            cout << "Receiver: " << receiverID << endl;
        }
        cout << "Amount: " << amount << endl;
        cout << "Date & Time: " << dateTime << endl;
        cout << "Remaining Balance: " << remainingBalance << endl;
        cout << "" << endl;
    }
};

#endif
