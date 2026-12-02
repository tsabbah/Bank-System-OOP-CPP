#pragma once
#include<iostream>
#include<string>
#include"InterfaceCommunication.h"
using namespace std;


class clsperson:public InterfaceCommunication {

private:

    string _FirstName;
    string _LastName;
    string _Email;
    string _Phone;


public:

    clsperson(string FirstName, string LastName, string Email, string Phone) {
        _FirstName = FirstName;
        _LastName = LastName;
        _Email = Email;
        _Phone = Phone;
    }


    void SetFirstName(const string &FirstName) {
        _FirstName = FirstName;
    }

    string GetFirstName() const {
        return _FirstName;
    }

    __declspec(property(get = GetFirstName, put = SetFirstName)) string FirstName;


    void SetLastName(const string &LastName) {
        _LastName = LastName;
    }

    string GetLastName() const {
        return _LastName;
    }

    _declspec(property(get = GetLastName, put = SetLastName)) string LastName;


    void SetEmail(const string &Email) {
        _Email = Email;
    }

    string GetEmail() const {
        return _Email;
    }

    _declspec(property(get = GetEmail, put = SetEmail)) string Email;

    void SetPhone(const string &Phone) {
        _Phone = Phone;
    }

    string GetPhone() const {
        return _Phone;
    }

    _declspec(property(get = GetPhone, put = SetPhone)) string Phone;


    string FullName() const {
        return _FirstName +" "+ _LastName;
    }


    virtual void SendEmail(string Title, string Body) {

    }
    virtual void SendFax(string Title, string Body) {

    }
    virtual void SendSMS(string Title, string Body) {

    }


};
