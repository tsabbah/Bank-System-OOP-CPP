#pragma once
#include<iostream>
#include<vector>
#include<fstream>
#include"clsString.h"
#include "clsPerson.h"
#include "clsUtil.h"

using namespace std;

class clsUser:public clsperson
{
private:

	enum enMode {
		EmptyMode = 0, 
		UpdateMode = 1,
		AddNewMode = 2
	};

	enMode _Mode;
	string _UserName;
	string _Password;
	int _Permission;

	bool _MarkedForDelete = false;

public :

	enum enPermission 
	{
		eAll = -1, pListClients = 1, pAddNewClient = 2, pDeleteClient = 4,
		pUpdateClients = 8, pFindClient = 16, pTranactions = 32, pManageUsers=64, pLoginHistory = 128
	};



	clsUser(enMode Mode, string FirstName, string LastName, string Email, string Phone, string UserName, string Password, int Permission):
		clsperson(FirstName, LastName, Email, Phone)
	{
		_Mode = Mode;
		_UserName = UserName;
		_Password = Password;
		_Permission = Permission;

		_MarkedForDelete = false;

	}


	void setUserName(string UserName) {
		_UserName = UserName;
	}

	string getUserName() {
		return _UserName;
	}
	
	_declspec(property(get = getUserName, put = setUserName)) string UserName;

	void setPassword(string Password) {
		_Password = Password;
	}

	string getPassword() {
		return _Password;
	}

	_declspec(property(get = getPassword, put = setPassword)) string Password;

	void setPermission(int Permission) {
		 _Permission = Permission;
	}

	int getPermission() {
		return _Permission;
	}

	_declspec(property(get = getPermission, put = setPermission)) int Permission;


	static string _ConverUserObjectToLine(clsUser User , string seperator="#//#") {

		string UserRecord = "";

		UserRecord += User.FirstName + seperator;
		UserRecord += User.LastName + seperator;
		UserRecord += User.Email + seperator;
		UserRecord += User.Phone + seperator;
		UserRecord += User.UserName + seperator;
		UserRecord +=clsUtil::EncryptText( User.Password,3) + seperator;
		UserRecord += to_string(User.Permission);

		return UserRecord;

	}



	static clsUser _ConvertLinetoUserObject(string Line, string seperator = "#//#") {

		vector<string>vString = clsString::Split(Line, seperator);

		return clsUser(enMode::UpdateMode, vString[0], vString[1], vString[2], vString[3],
			vString[4], clsUtil::DecryptText(vString[5],3), stoi(vString[6]) );
	}


	static vector<clsUser> _LoadUsersDataFromFile() {

		vector<clsUser>vUsers;

		fstream MyFile;
		MyFile.open("Users.txt", ios::in);

		string Line;
		while (getline(MyFile, Line)) {
			if(Line!="")
			vUsers.push_back(_ConvertLinetoUserObject(Line, "#//#"));
		}

		MyFile.close();
		return vUsers;
	}


	static void _SaveUsersDataToFile(vector<clsUser>vUsers) {

		fstream MyFile;
		MyFile.open("Users.txt", ios::out);

		if (MyFile.is_open()) {
			for (clsUser User : vUsers) {
				if(User._MarkedForDelete==false)
				MyFile << _ConverUserObjectToLine(User, "#//#") << endl;
			}

			MyFile.close();
		}
	}



	void _Update() {

		vector<clsUser>vUsers = _LoadUsersDataFromFile();

		for (clsUser &U : vUsers) {
			if (U.UserName == UserName) {
				U = *this;
				break;
			}
		}
		_SaveUsersDataToFile(vUsers);
	}


	static void AddDataLineToFile(string stDataLine) {

		fstream MyFile;
		MyFile.open("Users.txt", ios::out | ios::app);

		if (MyFile.is_open()) {
			MyFile << stDataLine << endl;

			MyFile.close();
		}

	}


	static clsUser _GetEmptyUserObject() {
		return clsUser(enMode::EmptyMode, "", "", "", "", "", "", 0);
	}


	bool isEmpty() {
		return (_Mode == enMode::EmptyMode);
	}


	bool MarkedForDeleted()
	{
		return _MarkedForDelete;
	}

	static clsUser Find(string UserName) {

		vector<clsUser>vUsers = _LoadUsersDataFromFile();

		for(clsUser u : vUsers) {
			if (u.UserName == UserName) {
				return u;
				break;
			}
		}
		return _GetEmptyUserObject();
	}


	static clsUser Find(string UserName , string Password) {

		fstream MyFile;
		MyFile.open("Users.txt", ios::in);

		string Line;
		while (getline(MyFile, Line)) {
			clsUser User = _ConvertLinetoUserObject(Line);
			if ((User.UserName == UserName && User.Password==Password)) {
				MyFile.close();
				return User;
				break;
			}
		}
		MyFile.close();
		return _GetEmptyUserObject();
	}


	enum enSaveResult {	svFaildEmptyObject = 0, 	svSucceeded = 1, 	svFaildUserExists = 2 };


	static bool IsUserExist(string UserName) {

		clsUser User = Find(UserName);
		return (!User.isEmpty());

	}

	static bool IsUserExist(string UserName,string Password) {

		clsUser User = Find(UserName,Password);
		return (!User.isEmpty());

	}

	 void _AddNew() {

		AddDataLineToFile(_ConverUserObjectToLine(*this)); 

	}



	enSaveResult Save() {

		switch (_Mode) {

		case enMode::EmptyMode:
			if (isEmpty())
				return enSaveResult::svFaildEmptyObject;
			break; 

		case enMode::UpdateMode:
			_Update();
			return enSaveResult::svSucceeded;
			break;

			case enMode::AddNewMode:
				if (IsUserExist(UserName)) {
					return enSaveResult::svFaildUserExists;
				}

				else {
					_AddNew();
					_Mode = enMode::UpdateMode;
					return enSaveResult::svSucceeded;
				}
				break;


		}

	}


	bool Delete() {

		vector<clsUser> vUsers;
		vUsers = _LoadUsersDataFromFile();
		for (clsUser &u : vUsers) {
			if (u.UserName == UserName) {
				u._MarkedForDelete = true;
				break;
			}
		}

		_SaveUsersDataToFile(vUsers);

		*this = _GetEmptyUserObject();

		return true;
	}



	static clsUser GetAddNewUserObject(string UserName)
	{
		return clsUser(enMode::AddNewMode, "", "", "", "", UserName, "", 0);
	}



	static vector <clsUser> GetUsersList()
	{
		return _LoadUsersDataFromFile();
	}

	 bool CheckAccessPermission(enPermission Currentpermission) {

		if (Currentpermission == enPermission::eAll) {
			return true;
		}

		if ((Currentpermission & this->Permission) == Currentpermission) {
			return true;
		}
		
			return false;
		
	}

};
