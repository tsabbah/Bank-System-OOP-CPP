#pragma once
#include<iostream>
#include "clsScreen.h"
#include "clsInputValidate.h"
#include "clsBankClient.h"

using namespace std;

class clsWithdrawScreen: protected clsScreen
{




















public:

	static void ShowWithDrawScreen() {

		_DrawScreenHeader("\t Withdraw screen","");

		cout << "\n Enter the Account Number : ";
		string AccountNumber ="";
		AccountNumber = clsInputValidate::ReadString();

		while  (!clsBankClient::IsClientExist(AccountNumber)) {
			cout << "\nThe Account number not Exit, Please Enter another : ";
			AccountNumber = clsInputValidate::ReadString();
		}

		clsBankClient Client = clsBankClient::Find(AccountNumber);
		Client.Print();

		cout << "\n Please enter the Amount Withdraw : ";
		double Amount = 0;
		Amount = clsInputValidate::ReadDblNumber();

		char Answer = 'n';
		cout << "\n Are you sure you want to perform this transaction [y/n] ? ";
		cin >> Answer;

		if (tolower(Answer) == 'y') {
			if (Client.withdraw(Amount)) {
				cout << "\n AmountWith Draw Suceesfully!\n";
				cout << "\n New Balance= " << Client.AccountBalance;
			}
			else {
				cout << "\nCannot withdraw, Insuffecient Balance!\n";
				cout << "\nAmout to withdraw is: " << Amount;
				cout << "\nYour Balance is: " << Client.AccountBalance;
			}
		}
		else {
			cout << "\nOperation was cancelled.\n ";
		}

	}









};

