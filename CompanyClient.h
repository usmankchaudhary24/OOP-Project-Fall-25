#define _CRT_SECURE_NO_WARNINGS
#ifndef COMPANYCLIENT_H
#define COMPANYCLIENT_H

#include "Person.h"
#include "Client.h"
#include "Loan.h"
#include <iostream>
#include <string>
using namespace std;

class CompanyClient : public Person, public Client
{
private:
	string companyName;
	string companyTaxNumber;
	int numberOfEmployees;
	Person** employees;
	Loan* loan;

public:
	CompanyClient() : Person(), Client()
	{
		companyName = "";
		companyTaxNumber = "";
		numberOfEmployees = 0;
		employees = nullptr;
		loan = nullptr;
	}

	CompanyClient(string name, string addr, string ph, string cnic, string login, string pass, double limit, string compName, string taxNum, int empCount) : Person(name, addr, ph, cnic), Client(login, pass, limit)
	{
		companyName = compName;
		companyTaxNumber = taxNum;
		numberOfEmployees = empCount;
		accountType = "BUSINESS";
		employees = new Person * [empCount];
		for (int i = 0; i < empCount; i++)
		{
			employees[i] = nullptr;
		}
		loan = nullptr;
	}

	void setCompanyName(string n)
	{
		companyName = n;
	}

	string getCompanyName() const
	{
		return companyName;
	}

	void setTaxNumber(string t)
	{
		companyTaxNumber = t;
	}

	string getTaxNumber() const
	{
		return companyTaxNumber;
	}

	void setEmployeeCount(int c)
	{
		numberOfEmployees = c;
	}

	int getEmployeeCount() const
	{
		return numberOfEmployees;
	}

	void createLoan(double amount, int years, double rate)
	{
		loan = new Loan(amount, years, rate);
		cout << "Company Loan Created Successfully" << endl;
	}

	Loan* getLoan()
	{
		return loan;
	}

	void assignEmployee(Person* p, int index)
	{
		if (index >= 0 && index < numberOfEmployees)
		{
			employees[index] = p;
		}
	}

	Person* getEmployee(int index)
	{
		if (index >= 0 && index < numberOfEmployees)
		{
			return employees[index];
		}
		return nullptr;
	}

	void displayInfo() override
	{
		cout << endl << "COMPANY CLIENT INFO: " << endl;
		cout << "Company Name: " << companyName << endl;
		cout << "Tax Number: " << companyTaxNumber << endl;
		cout << "Employees: " << numberOfEmployees << endl;
		cout << "Login ID: " << getLoginID() << endl;
		cout << "Balance: " << getBalance() << endl;
		if (loan)
		{
			loan->displayLoanInfo();
		}
		else
		{
			cout << "No loan applied." << endl;
		}
		cout << "" << endl;
	}

	string getAccountType() const override
	{
		return Client::getAccountType();
	}

	void deposit(double amount) override
	{
		balance += amount;
		cout << "Company deposit successful." << endl;
	}

	bool withdraw(double amount) override
	{
		if (amount > balance)
		{
			cout << "Insufficient Company Balance." << endl;
			return false;
		}
		balance -= amount;
		cout << "Company withdrawal successful." << endl;
		return true;
	}

	bool transfer(double amount, string receiverID) override
	{
		if (amount > balance)
		{
			cout << "Insufficient funds." << endl;
			return false;
		}
		balance -= amount;
		cout << "Company transfer successful." << endl;
		return true;
	}

	bool applyForLoan(double amount, double rate, int months)
	{
		if (loan != nullptr)
		{
			cout << "Loan request already pending or active." << endl;
			return false;
		}
		loan = new Loan(amount, rate, months);
		loan->setApproved(false);
		cout << "Loan requested successfully." << endl;
		return true;
	}
};

#endif
