#define _CRT_SECURE_NO_WARNINGS
#ifndef BANKSYSTEM_H
#define BANKSYSTEM_H


#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>
#include <ctime>
using namespace std;


#include "Person.h"
#include "Client.h"
#include "Loan.h"
#include "Transaction.h"
#include "Account.h"
#include "UserClient.h"
#include "CompanyClient.h"
#include "BankingEmployee.h"


class BankSystem
{
private:
    UserClient* userClients[200];
    CompanyClient* companyClients[50];
    BankingEmployee* employees[20];
    int userCount;
    int companyCount;
    int employeeCount;
    int companyEmployeeLinks[500][2];
    int linkCount;
    string pendingUserIDs[100];
    string pendingNames[100];
    string pendingAddresses[100];
    string pendingPhones[100];
    string pendingCNICs[100];
    string pendingLoginIDs[100];
    string pendingPasswords[100];
    double pendingLimits[100];
    string pendingAccountTypes[100];
    int pendingCount;
    int nextUserID;


    string generateCardNumber()
    {
        string cardNum = "";
        for (int i = 0; i < 16; i++)
        {
            cardNum += to_string(rand() % 10);
        }
        return cardNum;
    }


    int generateCardPIN()
    {
        return 1000 + (rand() % 9000);
    }

    // NEW: Save card to file
    void saveCardToFile(const string& userID, const string& cardNum, int pin)
    {
        ofstream fout("cards.txt", ios::app);
        fout << userID << ", " << cardNum << ", " << pin << endl;
        fout.close();
    }


    string getSimpleDate()
    {
        time_t now = time(0);
        tm* t = localtime(&now);
        string day = to_string(t->tm_mday);
        string month = to_string(1 + t->tm_mon);
        string year = to_string(1900 + t->tm_year);
        return day + "-" + month + "-" + year;
    }


public:
    BankSystem()
    {
        srand(time(0));
        userCount = 0;
        companyCount = 0;
        employeeCount = 0;
        linkCount = 0;
        pendingCount = 0;
        nextUserID = 4;
        for (int i = 0; i < 200; i++)
        {
            userClients[i] = nullptr;
        }
        for (int i = 0; i < 50; i++)
        {
            companyClients[i] = nullptr;
        }
        for (int i = 0; i < 20; i++)
        {
            employees[i] = nullptr;
        }
    }


    void viewUserMiniStatement(const string& userID)
    {
        UserClient* u = findUserByID(userID);
        if (!u)
        {
            cout << "User not found." << endl;
            return;
        }
        cout << endl << "" << endl;
        cout << "Mini Statement for User: " << u->getFullName() << endl;
        cout << "User ID: " << userID << endl;
        cout << "" << endl;
        if (u->getAccountCount() == 0)
        {
            cout << "No accounts found for this user." << endl;
            return;
        }
        for (int i = 0; i < u->getAccountCount(); i++)
        {
            Account* acc = u->getAccount(i);
            if (acc != nullptr)
            {
                acc->displayMiniStatement();
            }
        }
    }


    ~BankSystem()
    {
        for (int i = 0; i < userCount; i++)
        {
            delete userClients[i];
        }
        for (int i = 0; i < companyCount; i++)
        {
            delete companyClients[i];
        }
        for (int i = 0; i < employeeCount; i++)
        {
            delete employees[i];
        }
    }


    bool addUser(UserClient* u)
    {
        if (userCount >= 200)
        {
            return false;
        }
        userClients[userCount++] = u;
        return true;
    }


    bool addCompany(CompanyClient* c)
    {
        if (companyCount >= 50)
        {
            return false;
        }
        companyClients[companyCount++] = c;
        return true;
    }


    bool addEmployee(BankingEmployee* e)
    {
        if (employeeCount >= 20)
        {
            return false;
        }
        employees[employeeCount++] = e;
        return true;
    }


    void loadCompanyEmployees()
    {
        ifstream fin("companies_employees.txt");
        if (!fin)
        {
            cout << "companies_employees.txt not found. No employee-company links loaded." << endl;
            return;
        }
        linkCount = 0;
        while (!fin.eof() && linkCount < 500)
        {
            int userID, companyID;
            char comma;
            fin >> userID >> comma >> companyID;
            if (fin.fail())
            {
                break;
            }
            companyEmployeeLinks[linkCount][0] = userID;
            companyEmployeeLinks[linkCount][1] = companyID;
            linkCount++;
        }
        fin.close();
        cout << "Loaded " << linkCount << " employee-company links." << endl;
    }


    void saveCompanyEmployees()
    {
        ofstream fout("companies_employees.txt");
        for (int i = 0; i < linkCount; i++)
        {
            fout << companyEmployeeLinks[i][0] << ", " << companyEmployeeLinks[i][1] << endl;
        }
        fout.close();
    }


    string getCompanyIDForEmployee(string userID)
    {
        int uid;
        try
        {
            uid = stoi(userID);
        }
        catch (...)
        {
            return "";
        }
        for (int i = 0; i < linkCount; i++)
        {
            if (companyEmployeeLinks[i][0] == uid)
            {
                return to_string(companyEmployeeLinks[i][1]);
            }
        }
        return "";
    }


    bool addEmployeeLink(int userID, int companyID)
    {
        if (linkCount >= 500)
        {
            return false;
        }
        companyEmployeeLinks[linkCount][0] = userID;
        companyEmployeeLinks[linkCount][1] = companyID;
        linkCount++;
        return true;
    }
    void loadPendingAccounts()
    {
        ifstream fin("pending_accounts.txt");
        if (!fin)
        {
            cout << "No pending accounts file found." << endl;
            return;
        }
        pendingCount = 0;
        while (!fin.eof() && pendingCount < 100)
        {
            fin >> pendingUserIDs[pendingCount] >> pendingNames[pendingCount] >> pendingAddresses[pendingCount] >> pendingPhones[pendingCount] >> pendingCNICs[pendingCount] >> pendingLoginIDs[pendingCount] >> pendingPasswords[pendingCount] >> pendingLimits[pendingCount] >> pendingAccountTypes[pendingCount];
            if (fin.fail())
            {
                break;
            }
            int id = stoi(pendingUserIDs[pendingCount]);
            if (id >= nextUserID)
            {
                nextUserID = id + 1;
            }
            pendingCount++;
        }
        fin.close();
        cout << "Loaded " << pendingCount << " pending account(s)." << endl;
    }


    void savePendingAccounts()
    {
        ofstream fout("pending_accounts.txt");
        for (int i = 0; i < pendingCount; i++)
        {
            fout << pendingUserIDs[i] << " " << pendingNames[i] << " " << pendingAddresses[i] << " " << pendingPhones[i] << " " << pendingCNICs[i] << " " << pendingLoginIDs[i] << " " << pendingPasswords[i] << " " << pendingLimits[i] << " " << pendingAccountTypes[i] << endl;
        }
        fout.close();
    }


    bool registerNewAccount(string name, string addr, string ph, string cnic, string login, string pass, double estimatedLimit)
    {
        for (int i = 0; i < userCount; i++)
        {
            if (userClients[i]->getLoginID() == login)
            {
                cout << "Login ID already exists!" << endl;
                return false;
            }
        }
        for (int i = 0; i < pendingCount; i++)
        {
            if (pendingLoginIDs[i] == login)
            {
                cout << "Application already pending for this Login ID!" << endl;
                return false;
            }
        }
        if (pendingCount >= 100)
        {
            cout << "Pending queue is full. Try again later." << endl;
            return false;
        }
        pendingUserIDs[pendingCount] = to_string(nextUserID);
        pendingNames[pendingCount] = name;
        pendingAddresses[pendingCount] = addr;
        pendingPhones[pendingCount] = ph;
        pendingCNICs[pendingCount] = cnic;
        pendingLoginIDs[pendingCount] = login;
        pendingPasswords[pendingCount] = pass;
        pendingLimits[pendingCount] = estimatedLimit;
        if (estimatedLimit <= 100000)
        {
            pendingAccountTypes[pendingCount] = "Bronze";
        }
        else if (estimatedLimit <= 500000)
        {
            pendingAccountTypes[pendingCount] = "Gold";
        }
        else
        {
            pendingAccountTypes[pendingCount] = "Gold";
        }
        pendingCount++;
        nextUserID++;
        cout << endl << "Account application submitted successfully!" << endl;
        cout << "Your application is pending approval by bank employee." << endl;
        cout << "Assigned UserID: " << pendingUserIDs[pendingCount - 1] << endl;
        savePendingAccounts();
        return true;
    }


    void displayPendingAccounts()
    {
        if (pendingCount == 0)
        {
            cout << endl << "No pending account applications." << endl;
            return;
        }
        cout << endl << "PENDING ACCOUNT APPLICATIONS: " << endl;
        for (int i = 0; i < pendingCount; i++)
        {
            cout << endl << "[Application #" << (i + 1) << "]" << endl;
            cout << "UserID: " << pendingUserIDs[i] << endl;
            cout << "Name: " << pendingNames[i] << endl;
            cout << "Address: " << pendingAddresses[i] << endl;
            cout << "Phone: " << pendingPhones[i] << endl;
            cout << "CNIC: " << pendingCNICs[i] << endl;
            cout << "Login ID: " << pendingLoginIDs[i] << endl;
            cout << "Estimated Daily Limit: " << pendingLimits[i] << " PKR" << endl;
            cout << "Recommended Account Type: " << pendingAccountTypes[i] << endl;
            cout << "" << endl;
        }
        cout << "" << endl;
    }


    bool approvePendingAccount(int index)
    {
        if (index < 0 || index >= pendingCount)
        {
            cout << "Invalid application number." << endl;
            return false;
        }
        UserClient* u = new UserClient(pendingUserIDs[index], pendingNames[index], pendingAddresses[index], pendingPhones[index], pendingCNICs[index], pendingLoginIDs[index], pendingPasswords[index], pendingLimits[index]);
        string cardNum = generateCardNumber();
        int pin = generateCardPIN();
        string accID = "ACC" + pendingUserIDs[index] + "01";
        u->addAccount(accID, pendingAccountTypes[index], 0.0, cardNum, pin);
        saveCardToFile(pendingUserIDs[index], cardNum, pin);  // NEW: Save card to file
        addUser(u);
        cout << endl << "ACCOUNT APPROVED: " << endl;
        cout << "User: " << pendingNames[index] << endl;
        cout << "Account Type: " << pendingAccountTypes[index] << endl;
        cout << "Card Number: " << cardNum << endl;
        cout << "PIN: " << pin << endl;
        cout << "User can now login with: " << pendingLoginIDs[index] << "" << endl;
        for (int i = index; i < pendingCount - 1; i++)
        {
            pendingUserIDs[i] = pendingUserIDs[i + 1];
            pendingNames[i] = pendingNames[i + 1];
            pendingAddresses[i] = pendingAddresses[i + 1];
            pendingPhones[i] = pendingPhones[i + 1];
            pendingCNICs[i] = pendingCNICs[i + 1];
            pendingLoginIDs[i] = pendingLoginIDs[i + 1];
            pendingPasswords[i] = pendingPasswords[i + 1];
            pendingLimits[i] = pendingLimits[i + 1];
            pendingAccountTypes[i] = pendingAccountTypes[i + 1];
        }
        pendingCount--;
        savePendingAccounts();
        saveUsers();
        return true;
    }


    bool rejectPendingAccount(int index)
    {
        if (index < 0 || index >= pendingCount)
        {
            cout << "Invalid application number." << endl;
            return false;
        }
        cout << endl << "ACCOUNT REJECTED: " << endl;
        cout << "Application for " << pendingNames[index] << " has been rejected." << endl;
        for (int i = index; i < pendingCount - 1; i++)
        {
            pendingUserIDs[i] = pendingUserIDs[i + 1];
            pendingNames[i] = pendingNames[i + 1];
            pendingAddresses[i] = pendingAddresses[i + 1];
            pendingPhones[i] = pendingPhones[i + 1];
            pendingCNICs[i] = pendingCNICs[i + 1];
            pendingLoginIDs[i] = pendingLoginIDs[i + 1];
            pendingPasswords[i] = pendingPasswords[i + 1];
            pendingLimits[i] = pendingLimits[i + 1];
            pendingAccountTypes[i] = pendingAccountTypes[i + 1];
        }
        pendingCount--;
        savePendingAccounts();
        return true;
    }


    void loadUsers()
    {
        ifstream fin("users.txt");
        if (!fin)
        {
            return;
        }
        cout << endl << "GENERATING CARDS FOR THIS SESSION: " << endl;
        while (!fin.eof())
        {
            string id, name, addr, ph, cnic, login, pass;
            int numAccounts;
            fin >> id >> name >> addr >> ph >> cnic >> login >> pass >> numAccounts;
            if (fin.fail())
            {
                break;
            }
            UserClient* u = new UserClient(id, name, addr, ph, cnic, login, pass, 0);
            cout << endl << "User: " << name << " (Login: " << login << ")" << endl;
            for (int i = 0; i < numAccounts; i++)
            {
                string accID, accType;
                double balance;
                fin >> accID >> accType >> balance;
                if (fin.fail())
                {
                    break;
                }
                string cardNum = generateCardNumber();
                int pin = generateCardPIN();
                u->addAccount(accID, accType, balance, cardNum, pin);
                saveCardToFile(id, cardNum, pin);  // NEW: Save card to file
                cout << "  -> " << accType << " Account (" << accID << ")" << endl;
                cout << "     Card: " << cardNum << endl;
                cout << "     PIN:  " << pin << endl;
            }
            addUser(u);
            int uid = stoi(id);
            if (uid >= nextUserID)
            {
                nextUserID = uid + 1;
            }
        }
        cout << endl << "" << endl;
        fin.close();
    }


    void saveUsers()
    {
        ofstream fout("users.txt");
        for (int i = 0; i < userCount; i++)
        {
            UserClient* u = userClients[i];
            fout << u->getUserID() << " " << u->getFullName() << " " << u->getAddress() << " " << u->getPhone() << " " << u->getCNIC() << " " << u->getLoginID() << " " << u->getPassword() << " " << u->getAccountCount() << endl;
            for (int j = 0; j < u->getAccountCount(); j++)
            {
                Account* acc = u->getAccount(j);
                fout << acc->getAccountID() << " " << acc->getAccountType() << " " << acc->getBalance() << endl;
            }
        }
        fout.close();
    }
    void loadCompanies()
    {
        ifstream fin("companies.txt");
        if (!fin)
        {
            return;
        }
        while (!fin.eof())
        {
            string login, pass;
            string name, addr, ph, cnic;
            double limit = 0.0, balance = 0.0;
            string compName, taxNum;
            int empCount = 0;
            fin >> login >> pass >> name >> addr >> ph >> cnic >> limit >> balance >> compName >> taxNum >> empCount;
            if (fin.fail())
            {
                break;
            }
            CompanyClient* c = new CompanyClient(name, addr, ph, cnic, login, pass, limit, compName, taxNum, empCount);
            if (balance > 0)
            {
                c->deposit(balance);
            }
            addCompany(c);
        }
        fin.close();
    }


    void saveCompanies()
    {
        ofstream fout("companies.txt");
        for (int i = 0; i < companyCount; i++)
        {
            CompanyClient* c = companyClients[i];
            fout << c->getLoginID() << " " << c->getPassword() << " " << c->getFullName() << " " << c->getAddress() << " " << c->getPhone() << " " << c->getCNIC() << " " << c->getDailyLimit() << " " << c->getBalance() << " " << c->getCompanyName() << " " << c->getTaxNumber() << " " << c->getEmployeeCount() << endl;
        }
        fout.close();
    }


    void loadEmployees()
    {
        ifstream fin("employees.txt");
        if (!fin)
        {
            fin.open("admin.txt");
            if (!fin)
            {
                return;
            }
        }
        while (!fin.eof())
        {
            string empID, name, addr, ph, cnic, login, pass;
            fin >> empID >> name >> addr >> ph >> cnic >> login >> pass;
            if (fin.fail())
            {
                break;
            }
            BankingEmployee* e = new BankingEmployee(empID, name, addr, ph, cnic, login, pass);
            addEmployee(e);
        }
        fin.close();
    }


    void saveEmployees()
    {
        ofstream fout("employees.txt");
        for (int i = 0; i < employeeCount; i++)
        {
            BankingEmployee* e = employees[i];
            fout << e->getEmployeeID() << " " << e->getFullName() << " " << e->getAddress() << " " << e->getPhone() << " " << e->getCNIC() << " " << e->getLoginID() << " " << e->getPassword() << endl;
        }
        fout.close();
    }


    Client* loginUser(string loginID, string password)
    {
        for (int i = 0; i < userCount; i++)
        {
            if (userClients[i] != nullptr && userClients[i]->getLoginID() == loginID && userClients[i]->getPassword() == password)
            {
                return userClients[i];
            }
        }
        for (int i = 0; i < companyCount; i++)
        {
            if (companyClients[i] != nullptr && companyClients[i]->getLoginID() == loginID && companyClients[i]->getPassword() == password)
            {
                return companyClients[i];
            }
        }
        return nullptr;
    }


    BankingEmployee* loginEmployee(const string& loginID, const string& pass)
    {
        for (int i = 0; i < employeeCount; i++)
        {
            if (employees[i] != nullptr && employees[i]->getLoginID() == loginID && employees[i]->getPassword() == pass)
            {
                return employees[i];
            }
        }
        return nullptr;
    }


    UserClient* findUserByID(const string& id)
    {
        for (int i = 0; i < userCount; i++)
        {
            if (userClients[i] != nullptr && userClients[i]->getUserID() == id)
            {
                return userClients[i];
            }
        }
        return nullptr;
    }


    CompanyClient* findCompanyByID(const string& id)
    {
        for (int i = 0; i < companyCount; i++)
        {
            if (companyClients[i] != nullptr && companyClients[i]->getLoginID() == id)
            {
                return companyClients[i];
            }
        }
        try
        {
            int numID = stoi(id);
            for (int i = 0; i < companyCount; i++)
            {
                if (companyClients[i] != nullptr)
                {
                    string login = companyClients[i]->getLoginID();
                    if (login.length() > 4)
                    {
                        string numPart = login.substr(4);
                        if (stoi(numPart) == numID)
                        {
                            return companyClients[i];
                        }
                    }
                }
            }
        }
        catch (...)
        {
        }
        return nullptr;
    }


    bool transferAmount(Client* sender, const string& receiverID, double amount)
    {
        UserClient* recv = findUserByID(receiverID);
        if (!recv)
        {
            cout << "Receiver not found." << endl;
            return false;
        }
        if (sender->withdraw(amount))
        {
            recv->deposit(amount);
            ofstream tfile("transactions.txt", ios::app);
            tfile << getSimpleDate() << ", " << sender->getLoginID() << ", " << amount << ", Transfer, " << receiverID << endl;
            tfile.close();
            cout << "Transfer successful." << endl;
            return true;
        }
        return false;
    }


    bool depositTo(Client* c, double amount)
    {
        c->deposit(amount);
        ofstream tfile("transactions.txt", ios::app);
        tfile << getSimpleDate() << ", " << c->getLoginID() << ", " << amount << ", Deposit" << endl;
        tfile.close();
        return true;
    }


    bool withdrawFrom(Client* c, double amount)
    {
        if (c->withdraw(amount))
        {
            ofstream tfile("transactions.txt", ios::app);
            tfile << getSimpleDate() << ", " << c->getLoginID() << ", " << amount << ", Withdraw" << endl;
            tfile.close();
            return true;
        }
        return false;
    }


    void displayFraudulentAccounts()
    {
        cout << endl << "FRAUDULENT ACCOUNTS REPORT: " << endl;
        bool found = false;
        for (int i = 0; i < userCount; i++)
        {
            if (userClients[i] != nullptr)
            {
                for (int j = 0; j < userClients[i]->getAccountCount(); j++)
                {
                    Account* acc = userClients[i]->getAccount(j);
                    if (acc && acc->getIsFraudulent())
                    {
                        found = true;
                        cout << endl << "[FRAUD ALERT]" << endl;
                        cout << "User: " << userClients[i]->getFullName() << endl;
                        cout << "UserID: " << userClients[i]->getUserID() << endl;
                        cout << "Login: " << userClients[i]->getLoginID() << endl;
                        acc->displayAccountInfo();
                    }
                }
            }
        }
        if (!found)
        {
            cout << "No fraudulent accounts found." << endl;
        }
        cout << "" << endl;
    }


    bool clearFraudStatus(const string& userID, const string& cardNum)
    {
        UserClient* u = findUserByID(userID);
        if (!u)
        {
            return false;
        }
        for (int i = 0; i < u->getAccountCount(); i++)
        {
            Account* acc = u->getAccount(i);
            if (acc && acc->getCardNumber() == cardNum)
            {
                acc->resetFailedAttempts();
                cout << "Fraud status cleared for card: " << cardNum << endl;
                return true;
            }
        }
        return false;
    }


    bool freezeUser(const string& userID)
    {
        UserClient* u = findUserByID(userID);
        if (!u)
        {
            return false;
        }
        u->setFrozen(true);
        return true;
    }


    bool unfreezeUser(const string& userID)
    {
        UserClient* u = findUserByID(userID);
        if (!u)
        {
            return false;
        }
        u->setFrozen(false);
        return true;
    }


    bool approveCompanyLoan(const string& id)
    {
        CompanyClient* c = findCompanyByID(id);
        if (!c || !c->getLoan())
        {
            return false;
        }
        c->getLoan()->setApproved(true);
        return true;
    }


    bool rejectCompanyLoan(const string& id)
    {
        CompanyClient* c = findCompanyByID(id);
        if (!c || !c->getLoan())
        {
            return false;
        }
        c->getLoan()->setApproved(false);
        return true;
    }


    void displayAllUsers()
    {
        cout << endl << "All Users: " << endl;
        for (int i = 0; i < userCount; i++)
        {
            if (userClients[i])
            {
                userClients[i]->displayInfo();
            }
        }
    }


    void displayAllCompanies()
    {
        cout << endl << "All Companies: " << endl;
        for (int i = 0; i < companyCount; i++)
        {
            if (companyClients[i])
            {
                companyClients[i]->displayInfo();
            }
        }
    }


    void displayAllEmployees()
    {
        cout << endl << "All Employees: " << endl;
        for (int i = 0; i < employeeCount; i++)
        {
            if (employees[i])
            {
                cout << employees[i]->getEmployeeID() << " - " << employees[i]->getFullName() << endl;
            }
        }
    }
};


#endif
