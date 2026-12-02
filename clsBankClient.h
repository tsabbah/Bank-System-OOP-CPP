#pragma once
#include<iostream>
#include "clsString.h"
#include "clsInputValidate.h"
#include "clsPerson.h"
#include <vector>
#include <fstream>

using namespace std;

class clsBankClient : public clsperson {

public:
	enum enMode { EmptyMode = 0, UbdateMode = 1, AddNewMode = 2 };

private:

	enMode _Mode;
	string _AccountNumber;
	string _PinCode;
	float _AccountBalance;
	bool MarkForDelete = false;

public:

	clsBankClient(enMode Mode, string FirstName, string LastName,
		string Email, string Phone, string AccountNumber, string PinCode,
		float AccountBalance)

		: clsperson(FirstName, LastName, Email, Phone)
	{

		_Mode = Mode;
		_AccountNumber = AccountNumber;
		_PinCode = PinCode;
		_AccountBalance = AccountBalance;

	}

	string AccountNumber()
	{
		return _AccountNumber;
	}

	void SetPinCode(string PinCode)
	{
		_PinCode = PinCode;
	}

	string GetPinCode()
	{
		return _PinCode;
	}
	__declspec(property(get = GetPinCode, put = SetPinCode)) string PinCode;

	void SetAccountBalance(float AccountBalance)
	{
		_AccountBalance = AccountBalance;
	}

	float GetAccountBalance()
	{
		return _AccountBalance;
	}
	__declspec(property(get = GetAccountBalance, put = SetAccountBalance)) float AccountBalance;

	void Print()
	{
		cout << "\nClient Card:";
		cout << "\n___________________";
		cout << "\nFirstName   : " << FirstName;
		cout << "\nLastName    : " << LastName;
		cout << "\nFull Name   : " << FullName();
		cout << "\nEmail       : " << Email;
		cout << "\nPhone       : " << Phone;
		cout << "\nAcc. Number : " << _AccountNumber;
		cout << "\nPassword    : " << _PinCode;
		cout << "\nBalance     : " << _AccountBalance;
		cout << "\n___________________\n";

	}


	bool IsEmpty() {
		return (_Mode == enMode::EmptyMode);
	}


	static string _ConverClientObjectToLine(clsBankClient Client, string Seperator = "#//#") {

		string stClientRecord = "";

		stClientRecord += Client.FirstName + Seperator;
		stClientRecord += Client.LastName + Seperator;
		stClientRecord += Client.Email + Seperator;
		stClientRecord += Client.Phone + Seperator;
		stClientRecord += Client._AccountNumber + Seperator;
		stClientRecord += Client._PinCode + Seperator;
		stClientRecord += to_string(Client._AccountBalance);

		return stClientRecord;


	}

	static clsBankClient _GetEmptyClientObject()
	{
		return clsBankClient(enMode::EmptyMode, "", "", "", "", "", "", 0);
	}


	static clsBankClient _ConvertLinetoClientObject(string Line, string Seperator = "#//#") {

		vector<string>vClientData = clsString::Split(Line, Seperator);

		return clsBankClient(enMode::UbdateMode, vClientData[0], vClientData[1], vClientData[2],
			vClientData[3], vClientData[4], vClientData[5], stod(vClientData[6]));
	}


	static void _AddDataLineToFile(string  stDataLine) {

		fstream MyFile;
		MyFile.open("Clients.txt", ios::out | ios::app);

		if (MyFile.is_open()) {
			MyFile << stDataLine << endl;

			MyFile.close();
		}

	}

	static void _AddDataLineToFile(clsBankClient  Clients) {

		fstream MyFile;
		MyFile.open("Clients.txt", ios::out, ios::app);

		if (MyFile.is_open()) {
			string Line = _ConverClientObjectToLine(Clients);
			MyFile << Line << endl;

			MyFile.close();
		}

	}

	static clsBankClient Find(string AccountNumber) {

		fstream MyFile;
		MyFile.open("Clients.txt", ios::in);

		if (MyFile.is_open()) {
			string Line;
			while (getline(MyFile, Line)) {
				clsBankClient Client = _ConvertLinetoClientObject(Line, "#//#");
				if (Client._AccountNumber == AccountNumber) {
					MyFile.close();
					return Client;
				}
			}
			MyFile.close();
		}
		return _GetEmptyClientObject();
	}

	static void _SaveCleintsDataToFile(vector <clsBankClient> vClients) {

		fstream MyFile;
		MyFile.open("Clients.txt", ios::out);

		if (MyFile.is_open()) {
			string line;
			for (clsBankClient Client : vClients) {
				if (!Client.MarkForDelete)
					MyFile << _ConverClientObjectToLine(Client, "#//#") << endl;
			}
			MyFile.close();
		}

	}

	static  vector <clsBankClient> _LoadClientsDataFromFile() {

		vector<clsBankClient>vClients;

		fstream MyFile;
		MyFile.open("Clients.txt", ios::in);

		if (MyFile.is_open()) {
			string Line;
			while (getline(MyFile, Line)) {
				vClients.push_back(_ConvertLinetoClientObject(Line, "#//#"));
			}
		}
		MyFile.close();
		return vClients;
	}


	void _Update() {

		vector< clsBankClient>vClient = _LoadClientsDataFromFile();
		for (clsBankClient& Client : vClient) {
			if (Client._AccountNumber == AccountNumber()) {
				Client = *this;
				break;
			}
		}
		_SaveCleintsDataToFile(vClient);
	}


	static clsBankClient Find(string AccountNumber, string PinCode) {

		fstream MyFile;
		MyFile.open("Clients.txt", ios::in);

		if (MyFile.is_open()) {
			string Line;
			while (getline(MyFile, Line)) {
				clsBankClient client = _ConvertLinetoClientObject(Line, "#//#");
				if (client._AccountNumber == AccountNumber && client.PinCode == PinCode) {
					MyFile.close();
					return client;
				}
			}
			MyFile.close();
		}
		return _GetEmptyClientObject();
	}

	void _AddNew() {

		_AddDataLineToFile(_ConverClientObjectToLine(*this));

	}

	enum enSaveResult { svFaildEmptyObject = 0, svSucceeded = 1, svFaildAccountNumberExists = 3 };


	enSaveResult Save() {

		switch (_Mode) {

		case enMode::EmptyMode: return svFaildEmptyObject;
			break;

		case enMode::UbdateMode:

			_Update();
			return svSucceeded;
			break;


		case enMode::AddNewMode:
		{

			if (clsBankClient::IsClientExist(_AccountNumber))
			{
				return enSaveResult::svFaildAccountNumberExists;
			}
			else
			{
				_AddNew();

				_Mode = enMode::UbdateMode;
				return enSaveResult::svSucceeded;
			}

			break;
		}

		}
		return svFaildAccountNumberExists;
	}

	static bool IsClientExist(string AccountNumber)
	{

		clsBankClient Client1 = clsBankClient::Find(AccountNumber);
		return (!Client1.IsEmpty());
	}


	static clsBankClient GetAddNewClientObject(string AccountNumber) {

		return clsBankClient(enMode::AddNewMode, "", "", "", "", AccountNumber, "", 0);

	}

	bool Delete() {

		vector<clsBankClient>vClients = _LoadClientsDataFromFile();

		for (clsBankClient& c : vClients) {
			if (c._AccountNumber == this->AccountNumber()) {
				c.MarkForDelete = true;
				break;
			}
		}
		_SaveCleintsDataToFile(vClients);
		*this = _GetEmptyClientObject();
		return true;

	}

	static double GetTotalBalance() {

		vector<clsBankClient>vClients = _LoadClientsDataFromFile();
		double TotalBalance = 0;
		for (clsBankClient client : vClients) {
			TotalBalance += client.AccountBalance;
		}
		return TotalBalance;
	}


	void Deposit(double Amount) {

		_AccountBalance += Amount;
		Save();

	}


	  bool withdraw(double	Amount) {
		  if (Amount <= this->AccountBalance) {
			  AccountBalance -= Amount;
			  Save();
		  }
		  return false;
	  }


};
