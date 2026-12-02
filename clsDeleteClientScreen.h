#pragma once
#include<iostream>
#include "clsPerson.h"
#include "clsScreen.h"
#include "clsBankClient.h"
#include "clsInputValidate.h"

using namespace std;

class clsDeleteClientScreen:protected clsScreen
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

	static void ShowDeleteClientScreen() {

		_DrawScreenHeader("\t Delet Client Screen ", "");

		cout << "\n \t\t\t\t (Delete Client)" << endl;
		cout << "\n____________________________________________________________________________________\n";

		string AccountNumber = "";

		cout << "\nPlease Enter Account Number: ";
		AccountNumber = clsInputValidate::ReadString();
		while (!clsBankClient::IsClientExist(AccountNumber))
		{
			cout << "\nAccount number is not found, choose another one: ";
			AccountNumber = clsInputValidate::ReadString();
		}

		clsBankClient DeleteClient = clsBankClient::Find(AccountNumber);
		DeleteClient.Print();

		cout << "\n Are you sure yot want to delete this client y|n ? ";
		char Answer = 'n';
		cin >> Answer;

		if (tolower(Answer) == 'y') {
			if (DeleteClient.Delete()) {
				cout << "\n Client Delete Sucseesfully :-) \n ";
				DeleteClient.Print();
			}
		}
		else {
			cout << "\nError Client Was not Deleted\n";
		}

	}



};

