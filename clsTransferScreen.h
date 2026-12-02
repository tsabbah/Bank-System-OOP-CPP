#pragma once
#include<iostream>
#include"clsScreen.h"
#include"clsInputValidate.h"
#include"clsBankClient.h"
#include"clsTransferHistory.h"

using namespace std;

class clsTransferScreen :protected clsScreen
{

private:

	static void _PrintClient(clsBankClient Client)
	{
		cout << "\nClient Card:";
		cout << "\n___________________";
		cout << "\nFull Name   : " << Client.FullName();
		cout << "\nAcc. Number : " << Client.AccountNumber();
		cout << "\nBalance     : " << Client.AccountBalance;
		cout << "\n___________________\n";
	}



	static clsBankClient FoundClient(string s) {
		string AccountNumber;
		cout << s;
		AccountNumber = clsInputValidate::ReadString();

		while (!clsBankClient::IsClientExist(AccountNumber)) {
			cout << "\nThe Account not found,please Enter another : ";
			AccountNumber = clsInputValidate::ReadString();
		}

		clsBankClient Client = clsBankClient::Find(AccountNumber);
		_PrintClient(Client);

		return Client;
	}




	static void Transfer(clsBankClient& UserFrom, clsBankClient& UserTo, double Amount) {

		float UserFromBalanceBefor = UserFrom.AccountBalance;
		float UserToBalanceBefor = UserTo.AccountBalance;


		UserFrom.AccountBalance -= Amount;
		UserTo.AccountBalance += Amount;

		UserFrom.Save();
		UserTo.Save();

		clsTransferHistory::SaveTransferHistory(UserFrom, UserTo, Amount, UserFromBalanceBefor, UserToBalanceBefor);

		cout << "\n Transfer Done Successfully!";

		_PrintClient(UserFrom);
		_PrintClient(UserTo);
	}





public:



	static void ShowTransfer() {

		_DrawScreenHeader("\tTransferSacreen", "");

		clsBankClient UserFrom = FoundClient("\nPlease Enter Account Number to Transfer from : ");

		clsBankClient UserTo = FoundClient("\nPlease Enter Account Number to Transfer To : ");

		cout << "\nEnter Transfer Amount : ";

		double Amount = clsInputValidate::ReadDblNumber();

		while (Amount > UserFrom.AccountBalance && Amount > 0) {
			cout << "\namount Exceeds the Available Balance,Enter another Amount : ";
			Amount = clsInputValidate::ReadDblNumber();
		}

		cout << "\n Are yot Sure to you want to perform this operation ? y/n ? ";
		char Answer = 'n';
		cin >> Answer;
		if (tolower(Answer) == 'y') {
			Transfer(UserFrom, UserTo, Amount);
		}

		else {
			cout << "\n The operation Exit!";
		}


	}

};