#pragma once
#include<iostream>
#include "clsScreen.h"
#include "clsInputValidate.h"
#include "clsBankClient.h"

using namespace std;

class clsDepositScreen:protected clsScreen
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

	static void ShowDipositScreen() {

		_DrawScreenHeader("\t  Deposit Screen", "");

		cout << "\n Please Enter Account Number : ";
		string AccountNumber = "";
		AccountNumber=clsInputValidate::ReadString();

		while (!clsBankClient::IsClientExist(AccountNumber)) {
			cout << "\n The Account Number not Exit, Please Enter The Number again : ";
			AccountNumber = clsInputValidate::ReadString();
		}

		clsBankClient Client = clsBankClient::Find(AccountNumber);
		Client.Print();

		double Amount = 0;
		cout << "\n Please Enter deposit Amount : ";
		Amount = clsInputValidate::ReadDblNumber();

		cout << "\n Are you sure you want to perfrom this transaction ? [y / n] ? ";
		char Answer='n';
		cin >> Answer;

		if (tolower(Answer) == 'y') {
			Client.Deposit(Amount);
			cout << "\n Amount Deposit Sucseesfully!\n";
			cout << "\n New Balance is = " << Client.AccountBalance << endl;
		}

		else {
			cout << "\nOperation was cancelled.\n";
		}
	


	}




















};

