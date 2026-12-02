#pragma once
#include <iostream>
#include <iomanip>
#include"clsScreen.h"
#include "clsInputValidate.h"
#include "clsListUsersScreen.h"
#include "clsAddNewUserScreen.h"
#include "clsDeleteUserScreen.h"
#include "clsUpdateUserScreen.h"
#include "clsFindUserScreen.h"
#include "clsMainScreen.h"
#include "clsUser.h"

bool MUExit = true;

using namespace std;

class clsManageUsersScreen :protected clsScreen
{

private:

	enum enManageUsersMenueOptions {

		eListUsers = 1, eAddNewUser = 2, eDeleteUser = 3,
		eUpdateUser = 4, eFindUser = 5, eMainMenue = 6

	};


	static int ReadManageUsersMenueOption() {
		int Choose = 0;
		cout << left << setw(37) << "\n Choose what do you want to do? [1_6] ? ";
		Choose = clsInputValidate::ReadIntNumberBetween(1, 6, "Error Enter , Please Enter the number Between [1_6] : ");
		return Choose;
	}

	static void _GoBackToManageUsersMenue()
	{
		cout << "\n\nPress any key to go back to Manage Users Menue...";
		system("pause>0");
		ShowManageUsersMenue();
	}


	static void _ShowListUsersScreen() {

	//	cout << "\nList Users Screen Will be here.\n";
		clsListUsersScreen::ShowListUsers();
	}

	static void _ShowAddNewUserScreen() {

	//	 cout << "\nAdd New User Screen Will Be Here.\n";
		 clsAddNewUserScreen::ShowAddNewUserScreen();
	}

	static void _ShowDeleteScreen() {

	//	cout << "\nDelete User Screen Will Be Here.\n";
		clsDeleteUserScreen::ShowDelteUserscreen();
	}

	static void _ShowUpdateScreen() {

	//	cout << "\nUpdate User Screen Will Be Here.\n";
		clsUpdateUserScreen::ShowUpdateUserScreen();
	}

	static void _ShowFindScreen() {

	//	cout << "\nFind User Screen Will Be Here.\n";
		clsFindUserScreen::ShowFindUserScreen();
	}

	static void _ShowMainMenueScreen() {
		return;
	}


	static void _PerformManageUsersMenueOption(enManageUsersMenueOptions ManageUsersMenueOption) {

		switch (ManageUsersMenueOption) {

		case enManageUsersMenueOptions::eListUsers:
			system("cls");
			_ShowListUsersScreen();
			_GoBackToManageUsersMenue();
			break;

		case enManageUsersMenueOptions::eAddNewUser:
			system("cls");
			_ShowAddNewUserScreen();
			_GoBackToManageUsersMenue();
			break;

		case enManageUsersMenueOptions::eDeleteUser:
			system("cls");
			_ShowDeleteScreen();
			_GoBackToManageUsersMenue();
			break;


		case enManageUsersMenueOptions::eUpdateUser:
			system("cls");
			_ShowUpdateScreen();
			_GoBackToManageUsersMenue();
			break;


		case enManageUsersMenueOptions::eFindUser:
			system("cls");
			_ShowFindScreen();
			_GoBackToManageUsersMenue();
			break;


		case enManageUsersMenueOptions::eMainMenue:
		
			system("cls");
			MUExit = false;
		//	_ShowMainMenueScreen();
			return;
		


		}

	}





public:

	static void ShowManageUsersMenue() {

		MUExit=true;

		while (MUExit) {
			
			system("cls");
			_DrawScreenHeader("\t     Manage users Screen", "");

			cout << left << setw(30) << "\n\t\t\t=============================================";
			cout << left << setw(30) << "\n\t\t\t\t     Manage Users Menue ";
			cout << left << setw(30) << "\n\t\t\t=============================================\n";

			cout << left << setw(37) << "\t\t\t\t\t[1] List Users. \n";
			cout << left << setw(37) << "\t\t\t\t[2] Add New Users. \n";
			cout << left << setw(37) << "\t\t\t\t[3] Delete Users. \n";
			cout << left << setw(37) << "\t\t\t\t[4] Update Users. \n";
			cout << left << setw(37) << "\t\t\t\t[5] Find Users. \n";
			cout << left << setw(37) << "\t\t\t[6] Main Menue . \n";

			cout << left << setw(30) << "\t=============================================\n";

			_PerformManageUsersMenueOption((enManageUsersMenueOptions)ReadManageUsersMenueOption());

		}
	}


};

