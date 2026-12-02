
#pragma once
#include<iostream>
#include<string>
#include "clsString.h"
#include "clsDate.h"

class clsInputValidate {

public:

	 template <typename T> T  IsNumberBetween(T Number, T From, T To) {
		return (Number >= From && Number <= To);
	}


	/*static bool IsNumberBetween(int Number, int From, int To) {
		return (Number >= From && Number <= To);
	}

	static bool IsNumberBetween(double Number, double From, double To) {
		return (Number >= From && Number <= To);
	}*/

	static bool IsDateBetween(clsDate Date, clsDate From, clsDate To) {

		return (
				(clsDate::IsDate1AfterDate2(Date, From) || clsDate::IsDate1EqualDate2(Date, From)) &&
				(clsDate::IsDate1BeforeDate2(Date, To) || clsDate::IsDate1EqualDate2(Date, To))
				);

	}

	static int ReadIntNumber(string ErrorMessage = "Invalid Number, Enter again\n") {
		int no;
		while (!(cin >> no)) {
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			cout << ErrorMessage;
		}
		return no;
	}

	static int ReadIntNumberBetween(int From, int To, string ErrorMessage) {
		int no= ReadIntNumber(ErrorMessage);
		while (no<From || no>To) {
			cout << ErrorMessage << endl;
			no= ReadIntNumber("The Number Not Between From And To, Enter again\n");
		}
		return no;
	}

	static double ReadFloatNumber(string ErrorMessage = "Invalid Number, Enter again\n") {

		float no;
		while (!(cin >> no)) {
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			cout << ErrorMessage;
		}
		return no;

	}

	static double ReadFloatNumberBetween(double From, double To, string ErrorMessage) {

		float no = ReadFloatNumber(ErrorMessage);
		while (no<From || no>To) {
			no = ReadFloatNumber("The Number Not Between From And To, Enter again\n");
		}
		return no;

	}

	static double ReadDblNumber(string ErrorMessage = "Invalid Number, Enter again\n"){

		double no;
		while (!(cin >> no)) {
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			cout << ErrorMessage;
		}
		return no;

	}

	static double ReadDblNumberBetween(double From, double To, string ErrorMessage){

		double no = ReadDblNumber(ErrorMessage);
		while (no<From || no>To) {
			no = ReadDblNumber("The Number Not Between From And To, Enter again\n");
		}
		return no;

	}


	static bool IsValideDate(clsDate Date) {

		return clsDate::IsValidDate(Date);

	}

	static string ReadString() {

		string s;
		getline(cin >> ws, s);
		return s;

	}

};

























/*
#pragma once
#include <iostream>
#include <string>
#include "clsString.h"
#include "clsDate.h"

class clsInputValidate
{

public:

	static bool IsNumberBetween(short Number, short From, short To)
	{
		if (Number >= From && Number <= To)
			return true;
		else
			return false;
	}

	static bool IsNumberBetween(int Number, int From, int To)
	{
		if (Number >= From && Number <= To)
			return true;
		else
			return false;

	}

	static bool IsNumberBetween(double Number, double From, double To)
	{
		if (Number >= From && Number <= To)
			return true;
		else
			return false;
	}

	static bool IsDateBetween(clsDate Date, clsDate From, clsDate To)
	{
		//Date>=From && Date<=To
		if ((clsDate::IsDate1AfterDate2(Date, From) || clsDate::IsDate1EqualDate2(Date, From))
			&&
			(clsDate::IsDate1BeforeDate2(Date, To) || clsDate::IsDate1EqualDate2(Date, To))
			)
		{
			return true;
		}

		//Date>=To && Date<=From
		if ((clsDate::IsDate1AfterDate2(Date, To) || clsDate::IsDate1EqualDate2(Date, To))
			&&
			(clsDate::IsDate1BeforeDate2(Date, From) || clsDate::IsDate1EqualDate2(Date, From))
			)
		{
			return true;
		}

		return false;
	}

	static int ReadIntNumber(string ErrorMessage = "Invalid Number, Enter again\n")
	{
		int Number;
		while (!(cin >> Number)) {
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			cout << ErrorMessage;
		}
		return Number;
	}

	static int ReadIntNumberBetween(int From, int To, string ErrorMessage = "Number is not within range, Enter again:\n")
	{
		int Number = ReadIntNumber();

		while (!IsNumberBetween(Number, From, To))
		{
			cout << ErrorMessage;
			Number = ReadIntNumber();
		}
		return Number;
	}

	static double ReadFloatNumber(string ErrorMessage = "Invalid Number, Enter again\n")
	{
		float Number;
		while (!(cin >> Number)) {
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			cout << ErrorMessage;
		}
		return Number;
	}

	static double ReadFloatNumberBetween(double From, double To, string ErrorMessage = "Number is not within range, Enter again:\n")
	{
		float Number = ReadFloatNumber();

		while (!IsNumberBetween(Number, From, To)) {
			cout << ErrorMessage;
			Number = ReadDblNumber();
		}
		return Number;
	}

	static double ReadDblNumber(string ErrorMessage = "Invalid Number, Enter again\n")
	{
		double Number;
		while (!(cin >> Number)) {
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			cout << ErrorMessage;
		}
		return Number;
	}

	static double ReadDblNumberBetween(double From, double To, string ErrorMessage = "Number is not within range, Enter again:\n")
	{
		double Number = ReadDblNumber();

		while (!IsNumberBetween(Number, From, To)) {
			cout << ErrorMessage;
			Number = ReadDblNumber();
		}
		return Number;
	}

	static bool IsValideDate(clsDate Date)
	{
		return	clsDate::IsValidDate(Date);
	}

	static string ReadString()
	{
		string  S1 = "";
		// Usage of std::ws will extract all the whitespace characters
		getline(cin >> ws, S1);
		return S1;
	}
};

*/