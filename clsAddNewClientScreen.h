#pragma once
#include<iostream>
#include"clsScreen.h"
#include "clsBankClient.h"
#include "clsInputValidate.h"
#include<iomanip>

using namespace std; 

class clsAddNewClientScreen:protected clsScreen
{

private:

	static void ReadCllientInfo(clsBankClient& Client) {

		cout << "/Enter FirstName : ";
		Client.FirstName = clsInputValidate::ReadString();

		cout << "/Enter LastName : ";
		Client.LastName = clsInputValidate::ReadString();

		cout << "/Enter Email : ";
		Client.Email = clsInputValidate::ReadString();

		cout << "/Enter Phone : ";
		Client.Phone = clsInputValidate::ReadString();

		cout << "\nEnter PinCode: ";
		Client.PinCode = clsInputValidate::ReadString();

		cout << "\nEnter Account Balance: ";
		Client.AccountBalance = clsInputValidate::ReadFloatNumber();

	}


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

	static void ShowAddClientScreen() {

		

		_DrawScreenHeader("\t Add New Client Screen","");

			string AccountNumber = "";
			cout << " please Enter The AccountNumber : ";
			AccountNumber = clsInputValidate::ReadString();

			while (clsBankClient::IsClientExist(AccountNumber)) {
				cout << "The AccountNumber is Already Used , Pleasw Enter Another One : ";
				AccountNumber = clsInputValidate::ReadString();
			}
			clsBankClient NewClient = clsBankClient::GetAddNewClientObject(AccountNumber);

			ReadCllientInfo(NewClient);

			clsBankClient::enSaveResult SaveResult;

			SaveResult = NewClient.Save();

			switch (SaveResult)
			{
			case  clsBankClient::enSaveResult::svSucceeded:
			{
				cout << "\nAccount Addeded Successfully :-)\n";
				NewClient.Print();
				break;
			}
			case clsBankClient::enSaveResult::svFaildEmptyObject:
			{
				cout << "\nError account was not saved because it's Empty";
				break;
			}
			case clsBankClient::enSaveResult::svFaildAccountNumberExists:
			{
				cout << "\nError account was not saved because account number is used!\n";
				break;
			}
			}

		}

	






};

