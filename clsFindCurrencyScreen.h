#pragma once
#include<iostream>
#include<iomanip>
#include"clsScreen.h"
#include"clsString.h"
#include"clsCurrency.h"
#include"clsInputValidate.h"

using namespace std;

class clsFindCurrencyScreen:protected clsScreen
{

private:

	enum enChoiceFind{Code=1 , Country};


	static void _printCurrency(clsCurrency Currency) {

		cout  << "\n\nCurrency Card : \n";

		cout  << left << setw(30) << "\n_____________________________________\n";
		cout  << "Country : "<< Currency.Country()<<endl;
		cout  << "Code : " << Currency.CurrencyCode()<<endl;
		cout  << "Name : " << Currency.CurrencyName()<<endl;
		cout  << "Rate : " <<(Currency.Rate())<<endl;
		cout << left << setw(30) << "\n_____________________________________\n";

	}




	static void _FindCurrencyByCode() {

		cout << "\nPlease Enter Currency Code : ";

		string CurrencyCode;
		CurrencyCode = clsInputValidate::ReadString();

		clsCurrency Currency = clsCurrency::FindByCode(CurrencyCode);

		if (Currency.IsEmpty()) {
			cout << "\n\nCurrency not found! \n";
			return;
		}

		cout << "\n\nCurrency found:-)\n";
		_printCurrency(Currency);

	}



	static void _FindCurrencyByCountry() {

		cout << "\n\nPlease Enter Country Name : ";
		string Country;
		Country = clsInputValidate::ReadString();

		clsCurrency Currency = clsCurrency::FindByCountry(Country);

		if (Currency.IsEmpty()){
			cout << "\nNot Found!";
		return;
	}
	
		cout << "\nCurrency found:-) \n";
			_printCurrency(Currency);
	}



	static void _FindCurrency(enChoiceFind ChoiceFind) {

		switch (ChoiceFind) {

		case enChoiceFind::Code:
			_FindCurrencyByCode();
			break;

		case enChoiceFind::Country:
			_FindCurrencyByCountry();
			break;

		}

	}







public:

	static void ShowFindCurrencyScreen() {

		system("cls");
		_DrawScreenHeader("\tFind Currency Screen ", "");

		cout << "\n\n Find By [1]Code or [2]Country ? ";
		enChoiceFind Choice = enChoiceFind(clsInputValidate::ReadIntNumberBetween(1, 2, "Error Enter,Please Enter the No between [1,2] : "));

		_FindCurrency(Choice);

	}

};

