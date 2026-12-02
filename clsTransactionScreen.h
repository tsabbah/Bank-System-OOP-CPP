#pragma once
#include <iostream>
#include"clsScreen.h"
#include "clsInputValidate.h"
#include "clsDepositScreen.h"
#include "clsWithdrawScreen.h"
#include "clstotalBalancesScreen.h"
#include "iomanip"
#include "clsMainScreen.h"
#include "clsTransferScreen.h"

using namespace std;

bool TExit = true;

void ShowTransactionsMenue();

class clsTransactionScreen :protected clsScreen
{

private:

	enum enTransactionMenueOption {

		eDeposit = 1, eWithdraw,
		eshowTotalBalance,eTransfer,eTransferLog, eShowMainMenue

	};

	static short ReadTransactionsMenueOption() {

		cout << left << setw(30) << "\n Choose What do you want to do? [1-6] ?  ";
		short Choose = clsInputValidate::ReadIntNumberBetween(1, 6, "Oh! Please Enter Number Between [1-4] :-) ");
		return Choose;

	}


	static void _ShowDepositScreen() {
		cout << "\n Deposit Screen will be here....\n";
		clsDepositScreen::ShowDipositScreen();
	}

	static void _ShowWithdrawScreen() {
		cout << "\n Withdraw Screen will be here....\n";
		clsWithdrawScreen::ShowWithDrawScreen();
	}

	static void _ShowTotalBalanceScreen() {
		cout << "\nTotalBalance Screen will be here....\n";
		clsTotalBalancesScreen::ShowTotalBalance();
	}
	static void _ShowTransfereScreen() {
		cout << "\nTransfer Screen will be here....\n";
		clsTransferScreen::ShowTransfer();
	}

	static void _ShowTransHistoryScreen() {
		cout << "\nTransfer History Screen will be here....\n";
		clsTransferHistory::ShowTransferHistoryScreen();
	}

	static void  _ShowMainMenueScreen() {
		//clsMainScreen::ShowMainMenue();
	}




	static void _GoBackToTransactionsMenue()
	{
		cout << "\n\nPress any key to go back to Transactions Menue...";
		system("pause>0");
		ShowTransactionsMenue();

	}

	static void _PerformTransactionsMenueOption(enTransactionMenueOption TransactionMenueOption) {

		switch (TransactionMenueOption) {

		case enTransactionMenueOption::eDeposit:
			system("cls");
			_ShowDepositScreen();
			_GoBackToTransactionsMenue();
			break;


		case enTransactionMenueOption::eWithdraw:
			system("cls");
			_ShowWithdrawScreen();
			_GoBackToTransactionsMenue();
			break;

		case enTransactionMenueOption::eshowTotalBalance:
			system("cls");
			_ShowTotalBalanceScreen();
			_GoBackToTransactionsMenue();
			break;

		case enTransactionMenueOption::eTransfer:
			system("cls");
			_ShowTransfereScreen();
			_GoBackToTransactionsMenue();
			break;

		case enTransactionMenueOption::eTransferLog:
			system("cls");
			_ShowTransHistoryScreen();
			_GoBackToTransactionsMenue();
			break;

		case enTransactionMenueOption::eShowMainMenue:
			TExit = false;
			//_ShowMainMenueScreen();
			return;

		}
	}




	






public:

	static void ShowTransactionsMenue() {

		TExit = true;

		while (TExit) {

			system("cls");
			_DrawScreenHeader("\t\tTransaction Screen", "");

				cout << setw(20) << left << "" << "\t============================================\n";
				cout << setw(30) << left << "" << "\t\tTransaction Menue\n";
				cout << setw(20) << left << "" << "\t============================================\n";


				cout << left << setw(30) << "\n\t\t\t\t\t[1] Deposit\n";
				cout << left << setw(30) << "\t\t\t\t[2] Withdraw\n";
				cout << left << setw(30) << "\t\t\t\t[3]Total Balance\n";
				cout << left << setw(30) << "\t\t\t\t[4]Transfer\n";
				cout << left << setw(30) << "\t\t\t\t[5]Transfer History\n";
				cout << left << setw(30) << "\t\t\t\t\t[6]MainMenue\n";

				cout << left << setw(30) << "\n\t\t\t============================================\n";

				_PerformTransactionsMenueOption((enTransactionMenueOption)ReadTransactionsMenueOption());

		}
	}
	

};

