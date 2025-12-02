#define _CRT_SECURE_NO_WARNINGS
#ifndef PERSON_H
#define PERSON_H

#include <iostream>
#include <string>
using namespace std;

class Person
{
private:
    string fullName;
    string address;
    string phone;
    string cnic;

public:
    Person()
    {
        fullName = "";
        address = "";
        phone = "";
        cnic = "";
    }

    Person(string name, string addr, string ph, string cnicNum)
    {
        fullName = name;
        address = addr;
        phone = ph;
        cnic = cnicNum;
    }

    void setFullName(string n)
    {
        fullName = n;
    }

    void setAddress(string a)
    {
        address = a;
    }

    void setPhone(string p)
    {
        phone = p;
    }

    void setCNIC(string c)
    {
        cnic = c;
    }

    string getFullName() const
    {
        return fullName;
    }

    string getAddress() const
    {
        return address;
    }

    string getPhone() const
    {
        return phone;
    }

    string getCNIC() const
    {
        return cnic;
    }

    virtual ~Person()
    {
    }
};

#endif
