#pragma once
#include<iostream>
#include "clsUser.h"
#include "clsScreen.h"
#include "clsInputValidate.h"

using namespace std;

class clsDeleteUserScreen:protected clsScreen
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
		cout << "\nUser Name   : " << User.UserName;
		cout << "\nPassword    : " << User.Password;
		cout << "\nPermissions : " << User.Permission;
		cout << "\n___________________\n";

	}

public:

	static void ShowDelteUserscreen() {

		_DrawScreenHeader("\tDelete User Screen","");

		cout << "\nPlease Enter the User Name : ";
		string UserName = "";
		UserName = clsInputValidate::ReadString();

		while (!clsUser::IsUserExist(UserName)) {
			cout << "\n the User Name not Exit,please Enter the another one : ";
			UserName = clsInputValidate::ReadString();
		}

		clsUser DeleteUser = clsUser::Find(UserName);
		_PrintUser(DeleteUser);

		cout << "\nAre you sure you want to delete this User y/n? ";
		char Answer = 'n';
		cin >> Answer;

		if (tolower(Answer) == 'y') {

			if (DeleteUser.clsUser::Delete()) {
				cout << "\n the Delete Sucseesfully :-) \n";
				_PrintUser(DeleteUser);
			}
			else {
				cout << "\nError User Was not Deleted\n";
			}
		}

	}

};

