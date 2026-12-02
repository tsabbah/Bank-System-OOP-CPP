#pragma once
#include<iostream>
#include"clsScreen.h"
#include"clsBankClient.h"
#include "clsInputValidate.h"
#include "clsUtil.h"
#include <iomanip>

using namespace std;

class clsTotalBalancesScreen :protected clsScreen
{

private:


	static void printClientRecordBalanceLine(clsBankClient c) {

		cout << "|" << left << setw(25) << c.AccountNumber();
		cout << "|" << left << setw(25) << c.FullName();
		cout << "|" << left << setw(25) << c.AccountBalance;
	}



public:

	static void ShowTotalBalance() {

		vector<clsBankClient> vClients = clsBankClient::_LoadClientsDataFromFile();

		string Title = "\t Balances List Screen";
		string subTitle = "\t (" + to_string(vClients.size()) + ") Client(s)";

		_DrawScreenHeader(Title, subTitle);

		cout << "|" << left << setw(25) << "Account Number";
		cout << "|" << left << setw(25) << "Client Name";
		cout << "|" << left << setw(25) << "Balance";



		cout << "\n________________________________________";
		cout << "_____________________________________\n";

		double TotalBalance = clsBankClient::GetTotalBalance();

		if (vClients.empty()) {
			cout << "\t \t No Clients Available in the System !" << endl;
		}

		else {
			for (clsBankClient& Client : vClients) {
				printClientRecordBalanceLine(Client);
				cout << endl;
			}
		}

		cout << "\n ____________________________________________________________________________\n";
		cout << "\n\t\t\t\t\t Total Balance=  " << TotalBalance << endl;
		cout << "\t\t\t\t\t (" << clsUtil::NumberToText(TotalBalance) << ")\n";


	}

};

