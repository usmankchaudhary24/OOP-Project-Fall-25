#define _CRT_SECURE_NO_WARNINGS
#ifndef CLIENT_H
#define CLIENT_H

#include <iostream>
#include <string>
using namespace std;

class Client
{
protected:
	string loginID;
	string password;
	string accountType;
	double balance;
	double dailyWithdrawalLimit;
	bool isFrozen;

public:
	Client()
	{
		loginID = "";
		password = "";
		balance = 0.0;
		dailyWithdrawalLimit = 0.0;
		isFrozen = false;
	}

	Client(string id, string pass, double limit)
	{
		loginID = id;
		password = pass;
		balance = 0.0;
		dailyWithdrawalLimit = limit;
		isFrozen = false;
	}

	void assignAccountType()
	{
		if (dailyWithdrawalLimit <= 100000)
		{
			accountType = "Bronze";
		}
		else if (dailyWithdrawalLimit <= 500000)
		{
			accountType = "Gold";
		}
		else
		{
			accountType = "Business";
		}
	}

	virtual void setAccountType(const string& type)
	{
		accountType = type;
	}

	void setLoginID(string id)
	{
		loginID = id;
	}

	void setPassword(string pass)
	{
		password = pass;
	}

	void setDailyLimit(double limit)
	{
		dailyWithdrawalLimit = limit;
	}

	void setFrozen(bool status)
	{
		isFrozen = status;
	}

	string getLoginID() const
	{
		return loginID;
	}

	string getPassword() const
	{
		return password;
	}

	virtual double getBalance() const
	{
		return balance;
	}

	virtual double getDailyLimit() const
	{
		return dailyWithdrawalLimit;
	}

	bool getFrozen() const
	{
		return isFrozen;
	}

	virtual string getAccountType() const
	{
		return accountType;
	}

	virtual void deposit(double amount) = 0;
	virtual bool withdraw(double amount) = 0;
	virtual bool transfer(double amount, string id) = 0;
	virtual void displayInfo() = 0;

	virtual ~Client()
	{
	}
};

#endif
