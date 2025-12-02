#define _CRT_SECURE_NO_WARNINGS
#ifndef LOAN_H
#define LOAN_H

#include <iostream>
using namespace std;

class Loan
{
private:
    double loanAmount;
    int years;
    double interestRate;
    double monthlyInstallment;
    bool approved;

public:
    Loan()
    {
        loanAmount = 0;
        years = 0;
        interestRate = 0;
        monthlyInstallment = 0;
        approved = false;
    }

    Loan(double amount, int yrs, double rate)
    {
        loanAmount = amount;
        years = yrs;
        interestRate = rate;
        approved = false;
        calculateMonthlyInstallment();
    }

    void setLoanAmount(double amount)
    {
        loanAmount = amount;
    }

    void setYears(int yrs)
    {
        years = yrs;
    }

    void setInterestRate(double rate)
    {
        interestRate = rate;
    }

    void setApproved(bool value)
    {
        approved = value;
    }

    double getLoanAmount() const
    {
        return loanAmount;
    }

    int getYears() const
    {
        return years;
    }

    double getInterestRate() const
    {
        return interestRate;
    }

    bool isApproved() const
    {
        return approved;
    }

    double getMonthlyInstallment() const
    {
        return monthlyInstallment;
    }

    void calculateMonthlyInstallment()
    {
        double rateDecimal = interestRate / 100.0;
        double totalInterest = loanAmount * rateDecimal * years;
        double totalPayable = loanAmount + totalInterest;
        monthlyInstallment = totalPayable / (years * 12);
    }

    void displayLoanInfo() const
    {
        cout << "Loan Amount: " << loanAmount << " PKR" << endl;
        cout << "Years: " << years << endl;
        cout << "Interest Rate: " << interestRate << "%" << endl;
        cout << "Total Interest: " << (loanAmount * (interestRate / 100.0) * years) << " PKR" << endl;
        cout << "Total Payable: " << (loanAmount + (loanAmount * (interestRate / 100.0) * years)) << " PKR" << endl;
        cout << "Monthly Installment: " << monthlyInstallment << " PKR" << endl;
        cout << "Loan Status: " << (approved ? "Approved" : "Rejected") << endl;
    }
};

#endif
