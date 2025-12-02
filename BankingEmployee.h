#define _CRT_SECURE_NO_WARNINGS
#ifndef BANKINGEMPLOYEE_H
#define BANKINGEMPLOYEE_H

#include <iostream>
#include <string>
using namespace std;

#include "Person.h"
#include "Loan.h"
#include "Client.h"

class BankingEmployee : public Person
{
private:
    string employeeID;
    string loginID;
    string password;

public:
    BankingEmployee() : Person()
    {
        employeeID = "";
        loginID = "";
        password = "";
    }

    BankingEmployee(string empID, string name, string addr, string ph, string cnic, string login, string pass) : Person(name, addr, ph, cnic)
    {
        employeeID = empID;
        loginID = login;
        password = pass;
    }

    string getLoginID() const
    {
        return loginID;
    }

    string getPassword() const
    {
        return password;
    }

    string getEmployeeID() const
    {
        return employeeID;
    }

    void approveAccount(Client* c)
    {
        cout << "Account approved for client ID: " << c->getLoginID() << endl;
    }

    void rejectAccount(Client* c)
    {
        cout << "Account rejected for client ID: " << c->getLoginID() << endl;
    }

    void approveLoan(Loan* l)
    {
        if (l != nullptr)
        {
            l->setApproved(true);
            cout << "Loan approved." << endl;
        }
    }

    void rejectLoan(Loan* l)
    {
        if (l != nullptr)
        {
            l->setApproved(false);
            cout << "Loan rejected." << endl;
        }
    }

    void freezeAccount(Client* c)
    {
        c->setFrozen(true);
        cout << "Account frozen for client: " << c->getLoginID() << endl;
    }

    void unfreezeAccount(Client* c)
    {
        c->setFrozen(false);
        cout << "Account unfrozen for client: " << c->getLoginID() << endl;
    }

    void viewTransactions(string userID)
    {
        cout << "Viewing transactions for: " << userID << endl;
    }
};

#endif
