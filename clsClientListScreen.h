#pragma once
#include<iostream>
#include "clsScreen.h"
#include "clsBankClient.h"
#include "iomanip"
using namespace std;

class clsClientListScreen: protected clsScreen
{

private:

	static void printClientRecordLine(clsBankClient Client) {

		cout << "|" << left << setw(15) << Client.AccountNumber();
		cout << "|" << left << setw(15) << Client.FullName();
		cout << "|" << left << setw(15) << Client.Phone;
		cout << "|" << left << setw(20) << Client.Email;
		cout << "|" << left << setw(10) << Client.PinCode;
		cout << "|" << left << setw(10) << Client.AccountBalance;

	}

public:

	static void showClientsList() {

		if (!CheckAccessRights(clsUser::enPermission::pListClients)) {
			return;
		}

		vector<clsBankClient>vClients = clsBankClient::_LoadClientsDataFromFile();

		string Title = "\t Client List Screen";
		string SubTitle = "\t (" + to_string(vClients.size()) + ") Client(s).";

		_DrawScreenHeader(Title, SubTitle);

		cout << "\n________________________________________________";
		cout << "____________________________________________\n\n";

		cout << "|" << left << setw(15) << "Account Number";
		cout << "|" << left << setw(15) << "Client Name";
		cout << "|" << left << setw(15) << "Phone";
		cout << "|" << left << setw(20) << "Email";
		cout << "|" << left << setw(10) << "Pin Code";
		cout << "|" << left << setw(10) << "Balance";
		cout << "\n___________________________________________________";
		cout << "_________________________________________\n";

		if (vClients.size() == 0) {
			cout << "No Clients Available in the system :-)" << endl;
		}
		else {
			for (clsBankClient& Client : vClients) {
				printClientRecordLine(Client);
				cout << endl;
			}

			cout << "\n____________________________________________________";
			cout << "____________________________________________\n";
		}
	}


};

