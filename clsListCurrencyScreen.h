#pragma once
#include<iostream>
#include<iomanip>
#include"clsScreen.h"
#include"clsCurrency.h"



using namespace std;

class clsListCurrencyScreen:protected clsScreen
{

private:


	static void _PrintRecord(){

		vector<clsCurrency>vCurrency = clsCurrency::_LoadVectorCurrencyDataFromFile();

		for (clsCurrency c : vCurrency) {
			cout << left << "\t\t|" << setw(30) << c.Country();
			cout << left << "|" << setw(15) << c.CurrencyCode();
			cout << left << "|" << setw(45) << c.CurrencyName();
			cout << left << "|" << setw(15) << c.Rate();
			cout << endl;
		}

		cout << left << setw(30) << "\n\t\t______________________________________________________________________________________________________\n";

	}





public:

	static void ShowListCurrencyScreen() {

		system("cls");
		_DrawScreenHeader("\t Currency Screen ", "");

		cout <<left<<setw(30)<< "\n\t\t====================================================================================================\n";

		cout << left << "\t\t|" << setw(30) << "Country";
		cout << left << "|" << setw(15) << "CurrencyCode";
		cout << left << "|" << setw(45) << "CurrencyName";
		cout << left << "|" << setw(15) << "Rate";
		cout << left << setw(30) << "\n\t\t====================================================================================================\n";

		cout << endl;
		_PrintRecord();

	}













};

