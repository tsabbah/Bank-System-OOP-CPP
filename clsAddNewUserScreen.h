#pragma once
#include<iostream>
#include "clsScreen.h"
#include "clsInputValidate.h"
#include "clsUser.h"

using namespace std;

class clsAddNewUserScreen:protected clsScreen
{


private:

	static int _ReadPermissionsToSet() {

		int Permissions = 0;
		char Answer;

		cout << "\nDo you want to give full access? y/n? ";
		cin >> Answer;

		if (tolower(Answer) == 'y') {
			return -1;
		}

		cout << "\nDo you want to give access to : \n ";

		cout << "\nShow Client List? y/n? ";
		cin >> Answer;
		if (tolower(Answer) == 'y')
		{


			Permissions += clsUser::enPermission::pListClients;
		}

		cout << "\nAdd New Client? y/n? ";
		cin >> Answer;

		if (tolower(Answer) == 'y') {
			Permissions += clsUser::enPermission::pAddNewClient;
		}

		cout << "\n Delete Client? y/n : ";
		cin >> Answer;
		if (tolower(Answer) == 'y') {
			Permissions += clsUser::enPermission::pDeleteClient;
		}

		cout << "\n Update Client? y/n : ";
		cin >> Answer;
		if (tolower(Answer) == 'y') {
			Permissions += clsUser::enPermission::pUpdateClients;
		}


		cout << "\nFind Client? y/n? ";
		cin >> Answer;
		if (Answer == 'y' || Answer == 'Y')
		{
			Permissions += clsUser::enPermission::pFindClient;
		}

		cout << "\nTransactions? y/n? ";
		cin >> Answer;
		if (Answer == 'y' || Answer == 'Y')
		{
			Permissions += clsUser::enPermission::pTranactions;
		}

		cout << "\nLogin History ? y/n? ";
		cin >> Answer;
		if (Answer == 'y' || Answer == 'Y')
		{
			Permissions += clsUser::enPermission::pLoginHistory;
		}

		cout << "\nManage Users? y/n? ";
		cin >> Answer;
		if (Answer == 'y' || Answer == 'Y')
		{
			Permissions += clsUser::enPermission::pManageUsers;
		}

		return Permissions;

	}
	


	static void _ReadUserInfo(clsUser& User) {

		cout << "\nEnter The First Name : ";
		User.FirstName = clsInputValidate::ReadString();

		cout << "\nEnter The Last Name : ";
		User.LastName = clsInputValidate::ReadString();

		cout << "\nEnter The Email : ";
		User.Email = clsInputValidate::ReadString();

		cout << "\nEnter The phone : ";
		User.Phone = clsInputValidate::ReadString();

		cout << "\nEnter The password : ";
		User.Password = clsInputValidate::ReadString();

		cout << "\nEnter The Permission : ";
		User.Permission = _ReadPermissionsToSet();

	}

	static void _PrintUser(clsUser User) {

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

	static void  ShowAddNewUserScreen() {

		_DrawScreenHeader("\t  Add New User Screen", "");

		string UserName = "";
		cout << "Please Enter the User Name : ";
		UserName = clsInputValidate::ReadString();

		while (clsUser::IsUserExist(UserName)) {
			cout << "\nUserName Is Already Used, Choose another one: ";
			UserName = clsInputValidate::ReadString();
		}

		clsUser User = clsUser::GetAddNewUserObject(UserName);

		_ReadUserInfo(User);

		clsUser::enSaveResult SaveResult;

		SaveResult = User.Save();

		switch (SaveResult)
		{
		case  clsUser::enSaveResult::svSucceeded:
		{
			cout << "\nUser Addeded Successfully :-)\n";
			_PrintUser(User);
			break;
		}
		case clsUser::enSaveResult::svFaildEmptyObject:
		{
			cout << "\nError User was not saved because it's Empty";
			break;

		}
		case clsUser::enSaveResult::svFaildUserExists:
		{
			cout << "\nError User was not saved because UserName is used!\n";
			break;

		}

		}

	}






};