#pragma once
#include<iostream>
#include<fstream>
#include "clsUser.h"
#include "clsDate.h"
#include "clsString.h"
#include "clsScreen.h"

class clsLoginHistory:protected clsScreen
{


private:


	static short HowManyLogin(clsUser User) {

		int count = 1;

		fstream MyFile;
		MyFile.open("LoginHistory.txt", ios::in);

		if (MyFile.is_open()) {
			string Line;
			while (getline(MyFile, Line)) {
				if (Line != "") {
					vector<string>vString = clsString::Split(Line,"#//#");					
					if (User.UserName==vString[1]) {
						count++;
					}
				}
			}
		}
		MyFile.close();
		return count;
	}





	static string stLoginHistory(clsUser User, string seprator) {
		string DataLine = "";

		DataLine = clsDate::DateToString(clsDate::GetSystemDate()) + " _ "
			+ clsDate::stTheClock() + seprator
			+ (User.clsUser::UserName) + seprator
			+ User.clsUser::Password + seprator
			+ "(" + to_string(User.Permission)+")" + seprator
			+ to_string(HowManyLogin(User)) + "\n";

		return DataLine;
	}


	static void _print(vector<string>vstring) {

		for (string s : vstring) {
			vector<string>v = clsString::Split(s, "#//#");

			if (v.size() != 5)
				continue;

			cout << left << "\t   " <<"|"<< setw(30)<< v[0];
			cout << left << "|" << setw(15)<< v[1];
			cout << left << "|" << setw(15)<< v[2];
			cout << left << "|" << setw(15) << v[3];
			cout << left << "|" << setw(10) << v[4];
			cout << endl;
		}
	}


	static void _printHistoryLogin(vector<string>vstring) {

		cout << left << setw(30) << "\n\t========================================================================================\n";
		cout << left << "\t   " << "|" << setw(30) << "   Date/Time";
		cout << left << "|" << setw(15) << "UserName";
		cout << left << "|" << setw(15) << "Password";
		cout << left << "|" << setw(15) << "Permission";
		cout << left << "|" << setw(10) << "No";

		cout << left << setw(30) << "\n\t========================================================================================\n\n";

		_print(vstring);

		cout << left << setw(30) << "\n\t_______________________________________________________________________________________\n";



	}





public:

	static void SaveUserLoginHistory(clsUser User,string seprator="#//#") {

		fstream MyFile;
		MyFile.open("LoginHistory.txt", ios::app);
		if (MyFile.is_open()) {
			MyFile << stLoginHistory(User, seprator) << endl;

			MyFile.close();
		}
	}




	static void ScreenHistoryLogin() {

		if(!clsScreen::CheckAccessRights(clsUser::enPermission::pLoginHistory)) {
			return;
		}

		system("cls");

		_DrawScreenHeader("\t History Login Screen", "");

		vector<string>vString;

		fstream MyFile;
		MyFile.open("LoginHistory.txt", ios::in);

		if (MyFile.is_open()) {
			
			string line;
			while (getline(MyFile, line)) {
				vString.push_back(line);
			}
			MyFile.close();
			_printHistoryLogin(vString);
		}

	}



};

