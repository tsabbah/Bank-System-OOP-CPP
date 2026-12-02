#pragma once
#include<iostream>
#include "clsInputValidate.h"
#include "clsUser.h"
#include "clsScreen.h"

using namespace std;

class clsFindUserScreen: protected clsScreen
{

private:


	static void _PrintUser(clsUser User)
	{
		cout << "\nUser Card:";
		cout << "\n___________________";
		cout << "\nFirstName   : " << User.FirstName;
		cout << "\nLastName    : " << User.LastName;
		cout << "\nFull Name   : " << User.FullName();
		cout << "\nEmail       : " << User.Email;
		cout << "\nPhone       : " << User.Phone;
		cout << "\nUserName    : " << User.UserName;
		cout << "\nPassword    : " << User.Password;
		cout << "\nPermissions : " << User.Permission;
		cout << "\n___________________\n";

	}


public:

	static void ShowFindUserScreen() {

		_DrawScreenHeader("\tFind user Screen", "");
		cout << "\nPlease Enter the User Name : ";
		string UserName = "";
		UserName = clsInputValidate::ReadString();

		while (!clsUser::IsUserExist(UserName)) {
			cout << "\nthe User not found,Please Enter the another one : ";
			UserName = clsInputValidate::ReadString();
		}

		clsUser User = clsUser::Find(UserName);

		if (User.clsUser::isEmpty()) {
			cout << "\nUser was not found";
		}
		else {
			cout << "\nUser Found :-)\n";
		}
		_PrintUser(User);
	}


};

