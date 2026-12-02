#pragma once
#include<iostream>
#include<fstream>
#include<vector>
#include"clsScreen.h"
#include"clsInputValidate.h"
#include"clsBankClient.h"
#include"clsDate.h"
#include"clsUser.h"
#include"clsGlobal.h"

using namespace std;


class clsTransferHistory:clsScreen
{


private:

	struct stTransfer {

		string DateTime;
		 string UserFromAccNo;
		string UserToAccNo;
		string Amount;
		string UserFromBalBefor;
		string UserFromBalAfter;
		string UserToBalBefor;
		string UserToBalAfter;
		string UserName;

	};


	static void _print(vector<stTransfer> &vStru) {

		for (stTransfer &t : vStru) {
			
			cout << left << "\n\t |"<< setw(25) << t.DateTime;
			cout << left << "|" << setw(15) << t.UserFromAccNo;
			cout << left << "|" << setw(15) << t.UserToAccNo;
			cout << left << "|" << setw(10) << t.Amount;
			cout << left << "|" << setw(18) << t.UserFromBalBefor;
			cout << left << "|" << setw(18) << t.UserFromBalAfter;
			cout << left << "|" << setw(18) << t.UserToBalBefor;
			cout << left << "|" << setw(18) << t.UserToBalAfter;
			cout << left << "|" << setw(10) << t.UserName;

			cout << endl;

		}

  }





	static stTransfer _convertLineToStructer(string line) {

		vector<string>vLine = clsString::Split(line, "#//#");

		stTransfer transfer;

		if (vLine.size() != 9) 
			return transfer;
		

		transfer.DateTime = vLine[0];
		transfer.UserFromAccNo = vLine[1];
		transfer.UserToAccNo = vLine[2];
		transfer.Amount = vLine[3];
		transfer.UserFromBalBefor = vLine[4];
		transfer.UserFromBalAfter = vLine[5];
		transfer.UserToBalBefor = vLine[6];
		transfer.UserToBalAfter = vLine[7];
		transfer.UserName = vLine[8];

		return transfer;
	}




	static void _printRecord() {

		fstream MyFile;
		MyFile.open("TransferHistory.txt", ios::in);
		
		vector<stTransfer>vStru;

		if (MyFile.is_open()) {
			string line;
			while (getline(MyFile, line)) {

				vStru.push_back(_convertLineToStructer(line));
		    
			}

		 }
		MyFile.close();

		_print(vStru);
	}






public:


	static void SaveTransferHistory(clsBankClient &UserFrom,clsBankClient &UserTo,double Amount,float &UserFromBalanceBefor,float &UserToBalanceBefor) {

		fstream MyFile;
		MyFile.open("TransferHistory.txt", ios::app);

		if (MyFile.is_open()) {

			MyFile << clsDate::DateToString(clsDate::GetSystemDate()) << "_" << clsDate::stTheClock() << "#//#"
				<< UserFrom.AccountNumber() << "#//#"
				<< UserTo.AccountNumber() << "#//#"
				<< Amount << "#//#"
				<< UserFromBalanceBefor << "#//#"
				<< UserFrom.AccountBalance << "#//#"
				<< UserToBalanceBefor << "#//#"
				<< UserTo.AccountBalance << "#//#"
				<< CurrentUser.UserName << endl;

			MyFile.close();

		}

	}


	static void ShowTransferHistoryScreen() {

		 _DrawScreenHeader("\t Transfer History Screen ", "");

		cout << left << setw(30) << "\n\t===============================================================================";
		cout << left << setw(30) << "===============================================================================\n\n";


		cout << left << "\t |" << setw(25) << "   Date\Time";
		cout << left << "|" << setw(15) << "UserFromAccNo";
		cout << left << "|" << setw(15) << "UserToAccNo";
		cout << left << "|" << setw(10) << "Amount";
		cout << left << "|" << setw(18) << "UserFromBalBefor";
		cout << left << "|" << setw(18) << "UserFromBalAfter";
		cout << left << "|" << setw(18) << "UserToBalBefor";
		cout << left << "|" << setw(18) << "UserToBalAfter";
		cout << left << "|" << setw(10) << "UserName";

		cout << left << setw(30) << "\n\n\t===============================================================================";
		cout << left << setw(30) << "===============================================================================\n";

		_printRecord();

		cout << left << setw(30) << "\n\n\t===============================================================================";
		cout << left << setw(30) << "===============================================================================\n";

		


	}



};

