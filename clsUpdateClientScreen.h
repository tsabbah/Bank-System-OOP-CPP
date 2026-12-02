#pragma once
#include<iostream>
#include "clsScreen.h"
#include "clsBankClient.h"
#include "clsInputValidate.h"
#include "clsPerson.h"


class clsUpdateClientScreen:protected clsScreen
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



	static void print(clsBankClient Client) {

		cout << "\n Client Card";
		cout << "\n__________________________________";

		cout << "\nFirstName : " << Client.FirstName;
		cout << "\nLastName" << Client.LastName;
		cout << "\nFullName" << Client.FullName();
		cout << "\nEmail       : " << Client.Email;
		cout << "\nPhone       : " << Client.Phone;
		cout << "\nAcc. Number : " << Client.AccountNumber();
		cout << "\nPassword    : " << Client.PinCode;
		cout << "\nBalance     : " << Client.AccountBalance;
		cout << "\n___________________\n";

	}

public:

	static void ShowUpdateClientScreen() {

		_DrawScreenHeader("\t Updfate Client Screen", "");


		cout << "\n \t\t\t\t (Update Client)" << endl;
		cout << "\n____________________________________________________________________________________\n";

		string AccountNumber = "";
		cout << "Enter your Account Number : ";
		AccountNumber = clsInputValidate::ReadString();

		while (!clsBankClient::IsClientExist(AccountNumber)) {
			cout << "\nAccount number is not found, choose another one: ";
			AccountNumber = clsInputValidate::ReadString();
		}

		clsBankClient Client1 = clsBankClient::Find(AccountNumber);
		Client1.Print();

		cout << "\n\nUpdate Client Info:";
		cout << "\n____________________\n";

		ReadCllientInfo(Client1);

		clsBankClient::enSaveResult SaveResult;

		SaveResult = Client1.Save();

		switch (SaveResult)
		{
		case  clsBankClient::enSaveResult::svSucceeded:
		{
			cout << "\nAccount Updated Successfully :-)\n";
			Client1.Print();
			break;
		}
		case clsBankClient::enSaveResult::svFaildEmptyObject:
		{
			cout << "\nError account was not saved because it's Empty";
			break;

		}

		}



	}


};

