#pragma once
#include<iostream>
#include "clsScreen.h"
#include "clsMainScreen.h"
#include "clsUser.h"
#include "clsGlobal.h"
#include "clsDate.h"
#include "clsInputValidate.h"
#include "clsLoginHistory.h"

using namespace std;

class clsLoginScreen:protected clsScreen
{

private:

	/*static void _Login() {

		string UserName = "";
		string Password = "";

		cout << "Enter UserName : ";
		UserName = clsInputValidate::ReadString();
		cout << "Enter Password : ";
		Password = clsInputValidate::ReadString();

		while (!clsUser::IsUserExist(UserName, Password)) {

			cout << "\nInvlaid Username/Password!\n\n";
			cout << "Enter UserName : ";
			UserName = clsInputValidate::ReadString();
			cout << "Enter Password : ";
			Password = clsInputValidate::ReadString();
		}

		clsUser User = clsUser::Find(UserName, Password);
		if (!User.isEmpty()) {
			clsMainScreen::ShowMainMenue();
		}

	}*/



	static bool _Login() {
		
		short input = 3;
		

			string UserName = "";
			string Password = "";

			bool LoginFaild = false;

			do {

				if (LoginFaild) {
					cout << "\nInvalid Username/Password!\n";
					cout << "you have " << input << " attempts to login !.\n\n";
				}

				cout << "Enter UserName : ";
				UserName = clsInputValidate::ReadString();
				cout << "Enter Password : ";
				Password = clsInputValidate::ReadString();

				CurrentUser = clsUser::Find(UserName, Password);


				LoginFaild = CurrentUser.isEmpty();
			}

			while (LoginFaild && --input>0);

			if (input == 0) {
				cout << "\n \n you are Locked after 3 fail trials ! ";
				system("pause>0");
				return false;
			}
			clsLoginHistory::SaveUserLoginHistory(CurrentUser);
			clsMainScreen::ShowMainMenue();

			return true;
	}

	



public:

	static bool ShowLoginScreen() {

		system("cls");
		cout << "\n  (Tareq Sabbah)";
		_DrawScreenHeader("\t\tLogin Screen", "");

		return _Login();
	}

};
