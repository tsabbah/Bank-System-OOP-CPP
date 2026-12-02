#pragma once
#include<iostream>
#include<iomanip>
#include "clsInputValidate.h"
#include "clsScreen.h"
#include "clsCurrency.h"
#include "clsListCurrencyScreen.h"
#include "clsFindCurrencyScreen.h"
#include "clsUpdateCurrencyScreen.h"
#include "clsCalaculatorCurrency.h"

using namespace std;

bool CExit = true;

class clsCurrencyScreen:protected clsScreen
{

private:

	enum enCurrencyOption {
		ListCurrency=1,
		FindCurrency ,
		UpdateCurrency ,
		CurrencyCalculator,
		MainMenue 

	};



	static int ReadTheNoOfOption() {
		int Option;
		cout << "\n\tPlease Enter The Number of Option : ";
		Option = clsInputValidate::ReadIntNumberBetween(1, 5,"Error Enter,Please Enter the No between [1,5] : ");
		return Option;
	}



	static void _GoToCurrencyMenue() {
		cout << "\nPress any key to continue . . .";
		system("pause>0");
		ShowCurrencyMainMenueScreen();

	}





	static void _ShowListCurrencyScreen() {
		clsListCurrencyScreen::ShowListCurrencyScreen();
	}


	static void _ShowFindCurrencyScreen() {
		clsFindCurrencyScreen::ShowFindCurrencyScreen();
	}


	static void _ShowUpdateCurrencyScreen() {
	clsUpdateCurrencyScreen::ShowUpdateCurrencyScreen();
	}


	static void _ShowCurrencyCalculatorScreen() {
	clsCurrencyCalculatorScreen::ShowCurrencyCalculatorScreen();
	}





	static void _PerformCurrencyMenueOption(enCurrencyOption CurrencyOption) {

		switch (CurrencyOption) {

		case enCurrencyOption::ListCurrency:
			system("cls");
			_ShowListCurrencyScreen();
			_GoToCurrencyMenue();

		case enCurrencyOption::FindCurrency:
			system("cls");
			_ShowFindCurrencyScreen();
			_GoToCurrencyMenue();

		case enCurrencyOption::UpdateCurrency:
			system("cls");
			_ShowUpdateCurrencyScreen();
			_GoToCurrencyMenue();

		case enCurrencyOption::CurrencyCalculator:
			system("cls");
			_ShowCurrencyCalculatorScreen();
			_GoToCurrencyMenue();

		case enCurrencyOption::MainMenue:
			system("cls");
			CExit = false;
			return;


		}


	}



public:



	static void ShowCurrencyMainMenueScreen() {

		CExit = true;

		while (CExit) {

			system("cls");

			_DrawScreenHeader("\t\t Currency Screen ", "");

			cout << left << setw(30) << "\n\t\t\t===============================================\n";
			cout << "\t\t\t\t\t Currency Exhange Menue ";
			cout << left << setw(30) << "\n\t\t\t===============================================\n";
			cout << left << setw(30) << "\t\t\t\t\t [1]List Currency";
			cout << left << setw(30) << "\n\t\t\t\t\t [2]Find Currency";
			cout << left << setw(30) << "\n\t\t\t\t\t [3]Update Rate";
			cout << left << setw(30) << "\n\t\t\t\t\t [4]Currency Calculator";
			cout << left << setw(30) << "\n\t\t\t\t\t [5]Main Menue";

			cout << left << setw(30) << "\n\t\t\t===============================================\n";

			_PerformCurrencyMenueOption(enCurrencyOption(ReadTheNoOfOption()));
		}
	}



};

