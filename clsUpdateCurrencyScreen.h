#pragma once
#include<iostream>
#include<iomanip>
#include"clsScreen.h"
#include"clsString.h"
#include"clsCurrency.h"
#include"clsInputValidate.h"

using namespace std;

class clsUpdateCurrencyScreen:protected clsScreen
{

private:

	static void _printCurrency(clsCurrency Currency) {

		cout << "\n\nCurrency Card : \n";

		cout << left << setw(30) << "\n_____________________________________\n";
		cout << "Country : " << Currency.Country() << endl;
		cout << "Code : " << Currency.CurrencyCode() << endl;
		cout << "Name : " << Currency.CurrencyName() << endl;
		cout << "Rate : " << (Currency.Rate()) << endl;
		cout << left << setw(30) << "\n_____________________________________\n";

	}


	static void UpdateRate(clsCurrency &Currency) {

		cout << "\n\n Update Currency Rate: \n";
		cout << "____________________________________";
		cout << "\nEnter new Rate : ";
		float NewRate = 0;
		NewRate = clsInputValidate::ReadFloatNumber();

		Currency.UpdateRate(NewRate);
		Currency._Update();

		cout << "\n\n Currerncy Rate Updated Succesfully :-) \n";
		_printCurrency(Currency);
	}









public:

	static void ShowUpdateCurrencyScreen() {
		system("cls");
		_DrawScreenHeader("\t\t Update Rate ", "");

		cout << "\n\n Please Enter Currency Code : ";
		string Code=clsInputValidate::ReadString();

		clsCurrency Currency = clsCurrency::FindByCode(Code);

		if (Currency.IsEmpty()) {
			cout << "\n\nNot Found!\n";
			return;
		}

		_printCurrency(Currency);

		cout << "\n\nAre you sure you want to update the rate of this Currency y/n ? ";
		char Answer='n';
		cin >> Answer;
		if (tolower(Answer) == 'y') {
			UpdateRate(Currency);
		}
		else {
			cout << "\n\n Dont Completed Update!";
			return;
		}

	}


};

