#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <string>
using namespace std;

#include "BankSystem.h"
#include "UserClient.h"
#include "CompanyClient.h"
#include "BankingEmployee.h"

void userMenu(BankSystem& bank, Client* user);
void companyMenu(BankSystem& bank, CompanyClient* comp);
void employeeMenu(BankSystem& bank, BankingEmployee* emp);

int main()
{
    BankSystem bank;
    bank.loadUsers();
    bank.loadCompanies();
    bank.loadEmployees();
    bank.loadCompanyEmployees();
    bank.loadPendingAccounts();  // NEW: Load pending accounts
    
    int choice;
    while (true)
    {
        cout << endl << "BANK MANAGEMENT SYSTEM: " << endl;
        cout << "1. Login as User/Company" << endl;
        cout << "2. Login as Employee" << endl;
        cout << "3. Register New Account" << endl;  // NEW
        cout << "4. Exit" << endl;
        cout << "Enter choice: ";
        cin >> choice;
        
        if (choice == 1)
        {
            string loginID, pass;
            cout << "Login ID: ";
            cin >> loginID;
            cout << "Password: ";
            cin >> pass;
            Client* c = bank.loginUser(loginID, pass);
            if (!c)
            {
                cout << "Invalid login." << endl;
                cin.clear();
                cin.ignore(10000, '\n');
            }
            else
            {
                if (UserClient* u = dynamic_cast<UserClient*>(c))
                {
                    string compID = bank.getCompanyIDForEmployee(u->getUserID());
                    if (compID != "")
                    {
                        cout << endl << "" << endl;
                        cout << "ACCOUNT SELECTION: " << endl;
                        cout << "" << endl;
                        cout << "You are an employee of Company (ID: " << compID << ")" << endl;
                        cout << "1. Access Personal Account" << endl;
                        cout << "2. Access Company Account" << endl;
                        cout << "" << endl;
                        cout << "Enter choice: ";
                        int accChoice;
                        cin >> accChoice;
                        if (accChoice == 2)
                        {
                            CompanyClient* comp = bank.findCompanyByID(compID);
                            if (comp)
                            {
                                cout << endl << "Accessing Company Account: " << endl;
                                companyMenu(bank, comp);
                            }
                            else
                            {
                                cout << "Company account not found." << endl;
                            }
                        }
                        else
                        {
                            cout << endl << "Accessing Personal Account: " << endl;
                            userMenu(bank, u);
                        }
                    }
                    else
                    {
                        userMenu(bank, u);
                    }
                }
                else if (CompanyClient* co = dynamic_cast<CompanyClient*>(c))
                {
                    companyMenu(bank, co);
                }
            }
        }
        else if (choice == 2)
        {
            string loginID, pass;
            cout << "Employee Login ID: ";
            cin >> loginID;
            cout << "Password: ";
            cin >> pass;
            BankingEmployee* emp = bank.loginEmployee(loginID, pass);
            if (!emp)
            {
                cout << "Invalid employee login." << endl;
                cin.clear();
                cin.ignore(10000, '\n');
            }
            else
            {
                employeeMenu(bank, emp);
            }
        }
        else if (choice == 3)  // NEW: Register Account
        {
            cout << endl << "NEW ACCOUNT REGISTRATION: " << endl;
            string name, addr, phone, cnic, login, pass;
            double estimatedLimit;
            
            cout << "Full Name (no spaces, use underscore): ";
            cin >> name;
            cout << "Address (no spaces): ";
            cin >> addr;
            cout << "Phone: ";
            cin >> phone;
            cout << "CNIC: ";
            cin >> cnic;
            cout << "Login ID: ";
            cin >> login;
            cout << "Password: ";
            cin >> pass;
            cout << "Estimated Daily Withdrawal Limit (PKR): ";
            cin >> estimatedLimit;
            
            bank.registerNewAccount(name, addr, phone, cnic, login, pass, estimatedLimit);
        }
        else if (choice == 4)  // Changed from 3 to 4
        {
            cout << "Saving all data..." << endl;
            bank.saveUsers();
            bank.saveCompanies();
            bank.saveEmployees();
            bank.saveCompanyEmployees();
            bank.savePendingAccounts();  // NEW: Save pending accounts
            cout << "Goodbye!" << endl;
            break;
        }
        else
        {
            cout << "Invalid option." << endl;
        }
    }
    return 0;
}

void userMenu(BankSystem& bank, Client* user)
{
    UserClient* u = dynamic_cast<UserClient*>(user);
    if (!u)
    {
        return;
    }
    u->displayAllAccounts();
    if (u->getAccountCount() == 0)
    {
        cout << "You have no accounts. Please contact bank staff." << endl;
        return;
    }
    string cardNum;
    int pin;
    cout << endl << "Enter Card Number to access account: ";
    cin >> cardNum;
    cout << "Enter PIN: ";
    cin >> pin;
    if (!u->selectAccountByCard(cardNum, pin))
    {
        cout << "Authentication failed. Returning to main menu." << endl;
        return;
    }
    int choice;
    do
    {
        cout << endl << "USER MENU: " << endl;
        cout << "Current Account: " << u->getAccountType() << " | Balance: " << u->getBalance() << " PKR" << endl;
        cout << "1. Deposit" << endl;
        cout << "2. Withdraw" << endl;
        cout << "3. Transfer" << endl;
        cout << "4. Mini Statement (Last 3 Transactions)" << endl;
        cout << "5. Switch Account/Card" << endl;
        cout << "6. View All Accounts" << endl;
        cout << "7. View Current Account Info" << endl;
        cout << "8. Logout" << endl;
        cout << "Enter: ";
        cin >> choice;
        if (choice == 1)
        {
            cout << "Enter PIN to confirm: ";
            cin >> pin;
            if (u->getCurrentAccount()->verifyPIN(pin))
            {
                double amt;
                cout << "Amount: ";
                cin >> amt;
                bank.depositTo(u, amt);
            }
            else
            {
                cout << "Transaction declined due to incorrect PIN." << endl;
            }
        }
        else if (choice == 2)
        {
            cout << "Enter PIN to confirm: ";
            cin >> pin;
            if (u->getCurrentAccount()->verifyPIN(pin))
            {
                double amt;
                cout << "Amount: ";
                cin >> amt;
                bank.withdrawFrom(u, amt);
            }
            else
            {
                cout << "Transaction declined due to incorrect PIN." << endl;
            }
        }
        else if (choice == 3)
        {
            cout << "Enter PIN to confirm: ";
            cin >> pin;
            if (u->getCurrentAccount()->verifyPIN(pin))
            {
                string id;
                double amt;
                cout << "Receiver UserID: ";
                cin >> id;
                cout << "Amount: ";
                cin >> amt;
                bank.transferAmount(u, id, amt);
            }
            else
            {
                cout << "Transaction declined due to incorrect PIN." << endl;
            }
        }
        else if (choice == 4)
        {
            u->displayMiniStatement();
        }
        else if (choice == 5)
        {
            u->displayAllAccounts();
            cout << endl << "Enter Card Number: ";
            cin >> cardNum;
            cout << "Enter PIN: ";
            cin >> pin;
            u->selectAccountByCard(cardNum, pin);
        }
        else if (choice == 6)
        {
            u->displayAllAccounts();
        }
        else if (choice == 7)
        {
            u->displayInfo();
        }
        if (u->getCurrentAccount() && u->getCurrentAccount()->getIsFraudulent())
        {
            cout << endl << "Your account has been frozen due to suspicious activity." << endl;
            cout << "Logging out..." << endl;
            break;
        }
    } while (choice != 8);
}

void companyMenu(BankSystem& bank, CompanyClient* comp)
{
    int choice;
    do
    {
        cout << endl << "COMPANY MENU: " << endl;
        cout << "Company: " << comp->getCompanyName() << endl;
        cout << "Balance: " << comp->getBalance() << " PKR" << endl;
        cout << "1. Deposit" << endl;
        cout << "2. Withdraw" << endl;
        cout << "3. Transfer to User" << endl;
        cout << "4. Show Company Info" << endl;
        cout << "5. Request Loan" << endl;
        cout << "6. Logout" << endl;
        cout << "Enter: ";
        cin >> choice;
        if (choice == 1)
        {
            double amt;
            cout << "Amount: ";
            cin >> amt;
            bank.depositTo(comp, amt);
        }
        else if (choice == 2)
        {
            double amt;
            cout << "Amount: ";
            cin >> amt;
            bank.withdrawFrom(comp, amt);
        }
        else if (choice == 3)
        {
            string id;
            double amt;
            cout << "Receiver UserID: ";
            cin >> id;
            cout << "Amount: ";
            cin >> amt;
            bank.transferAmount(comp, id, amt);
        }
        else if (choice == 4)
        {
            comp->displayInfo();
        }
        else if (choice == 5)
        {
            double amount, rate;
            int years;
            cout << "Loan Amount: ";
            cin >> amount;
            cout << "Interest Rate (%): ";
            cin >> rate;
            cout << "Years: ";
            cin >> years;
            comp->createLoan(amount, years, rate);
            cout << "Loan request submitted." << endl;
        }
    } while (choice != 6);
}

void employeeMenu(BankSystem& bank, BankingEmployee* emp)
{
    int choice;
    do
    {
        cout << endl << "EMPLOYEE MENU: " << endl;
        cout << "1. View All Users" << endl;
        cout << "2. View All Companies" << endl;
        cout << "3. Freeze User" << endl;
        cout << "4. Unfreeze User" << endl;
        cout << "5. Approve Loan" << endl;
        cout << "6. Reject Loan" << endl;
        cout << "7. View Fraudulent Accounts" << endl;
        cout << "8. Clear Fraud Status" << endl;
        cout << "9. View User Transaction History" << endl;
        cout << "10. View Pending Account Applications" << endl;  // NEW
        cout << "11. Approve Account Application" << endl;        // NEW
        cout << "12. Reject Account Application" << endl;         // NEW
        cout << "13. Logout" << endl;
        cout << "Enter: ";
        cin >> choice;
        
        if (choice == 1)
        {
            bank.displayAllUsers();
        }
        else if (choice == 2)
        {
            bank.displayAllCompanies();
        }
        else if (choice == 3)
        {
            string id;
            cout << "UserID to freeze: ";
            cin >> id;
            if (bank.freezeUser(id))
            {
                cout << "User frozen successfully." << endl;
            }
            else
            {
                cout << "User not found." << endl;
            }
        }
        else if (choice == 4)
        {
            string id;
            cout << "UserID to unfreeze: ";
            cin >> id;
            if (bank.unfreezeUser(id))
            {
                cout << "User unfrozen successfully." << endl;
            }
            else
            {
                cout << "User not found." << endl;
            }
        }
        else if (choice == 5)
        {
            string id;
            cout << "Company LoginID: ";
            cin >> id;
            if (bank.approveCompanyLoan(id))
            {
                cout << "Loan approved successfully." << endl;
            }
            else
            {
                cout << "Loan not found or company not found." << endl;
            }
        }
        else if (choice == 6)
        {
            string id;
            cout << "Company LoginID: ";
            cin >> id;
            if (bank.rejectCompanyLoan(id))
            {
                cout << "Loan rejected." << endl;
            }
            else
            {
                cout << "Loan not found or company not found." << endl;
            }
        }
        else if (choice == 7)
        {
            bank.displayFraudulentAccounts();
        }
        else if (choice == 8)
        {
            string userID, cardNum;
            cout << "UserID: ";
            cin >> userID;
            cout << "Card Number: ";
            cin >> cardNum;
            if (bank.clearFraudStatus(userID, cardNum))
            {
                cout << "Fraud status cleared. User can try again." << endl;
            }
            else
            {
                cout << "User or card not found." << endl;
            }
        }
        else if (choice == 9)
        {
            string userID;
            cout << "Enter UserID: ";
            cin >> userID;
            bank.viewUserMiniStatement(userID);
        }
        else if (choice == 10)  // NEW: View Pending Applications
        {
            bank.displayPendingAccounts();
        }
        else if (choice == 11)  // NEW: Approve Application
        {
            bank.displayPendingAccounts();
            int appNum;
            cout << endl << "Enter Application Number to approve (1, 2, 3...): ";
            cin >> appNum;
            bank.approvePendingAccount(appNum - 1);
        }
        else if (choice == 12)  // NEW: Reject Application
        {
            bank.displayPendingAccounts();
            int appNum;
            cout << endl << "Enter Application Number to reject (1, 2, 3...): ";
            cin >> appNum;
            bank.rejectPendingAccount(appNum - 1);
        }
    } while (choice != 13);  // Changed from 10 to 13
}
