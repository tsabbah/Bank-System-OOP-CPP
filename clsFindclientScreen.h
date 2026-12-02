#pragma once
#include<iostream>
#include "clsScreen.h"
#include "clsInputValidate.h"
#include "clsBankClient.h"

using namespace std;

class clsFindclientScreen:protected clsScreen
{

private:

    static void _PrintClient(clsBankClient Client)
    {
        cout << "\nClient Card:";
        cout << "\n___________________";
        cout << "\nFirstName   : " << Client.FirstName;
        cout << "\nLastName    : " << Client.LastName;
        cout << "\nFull Name   : " << Client.FullName();
        cout << "\nEmail       : " << Client.Email;
        cout << "\nPhone       : " << Client.Phone;
        cout << "\nAcc. Number : " << Client.AccountNumber();
        cout << "\nPassword    : " << Client.PinCode;
        cout << "\nBalance     : " << Client.AccountBalance;
        cout << "\n___________________\n";
    }


public:

    static void ShowFindClientScreen() {

        _DrawScreenHeader("\t Find Client Screen", "");

        cout << "\nPlease Enter Account Number: ";
        string Accountnumber = clsInputValidate::ReadString();
       while (!clsBankClient::IsClientExist(Accountnumber)) {
            cout << "\n Account Number not Found , Choose another one : ";
            Accountnumber = clsInputValidate::ReadString();
        }
       clsBankClient Client = clsBankClient::Find(Accountnumber);
       if (!Client.IsEmpty()) {
           cout << "\n Client Found:-) \n";
       }
       else {
           cout << "\n Client not found :-) \n";
       }
       _PrintClient(Client);
    }

};

