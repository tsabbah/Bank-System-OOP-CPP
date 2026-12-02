#pragma once
#include<iostream>
#include "clsUser.h"
#include "clsScreen.h"
#include<iomanip>


using namespace std;

class clsListUsersScreen:protected clsScreen
{


private:

	static void _PrintUserRecordLine(clsUser User) {

		cout << "  |" << left << setw(15) << User.UserName;
		cout << "  |" << left << setw(20) << User.FullName();
		cout << "  |" << left << setw(15) << User.Phone;
		cout << "  |" << left << setw(20) << User.Email;
		cout << "  |" << left << setw(15) << User.Password;
		cout << "  |" << left << setw(15) << User.Permission;

	}



public:

	static void ShowListUsers(){

		vector<clsUser>vUsers = clsUser::_LoadUsersDataFromFile();

		string Title = "\t  User List Screen";
		string SubTitle = "\t    (" + to_string(vUsers.size()) + ") User(s).";

		_DrawScreenHeader(Title, SubTitle);
		      
		cout << left << setw(30) << "\n  ___________________________________________________________";
		cout<<"___________________________________________________________\n\n";

		cout << "  |" << left << setw(15) << "User Name";
		cout << "  |" << left << setw(20) << "Full Name";
		cout << "  |" << left << setw(15) << "Phone";
		cout << "  |" << left << setw(20) << "Email";
		cout << "  |" << left << setw(15) << "Password";
		cout << "  |" << left << setw(15) << "Permissions";

		cout << left << setw(30) << "\n  ________________________________________________________________________";
		cout<<"______________________________________________\n\n";
		

		if (vUsers.size() == 0) {
			cout << "\n\t\t\t\tNo Users Available In the System! \n";
		}
		else {
			for (clsUser User : vUsers) {
				cout << endl;
				_PrintUserRecordLine(User);
				cout << endl;
			}

			cout << left << setw(30) << "\n  ____________________________________________________________________________";
			cout << "___________________________________________\n\n";

		}







		}






};

