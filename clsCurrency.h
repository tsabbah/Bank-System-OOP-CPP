#pragma once
#include<iostream>
#include<string>
#include<vector>
#include"clsScreen.h"
#include"clsString.h"

using namespace std;

class clsCurrency
{

private:

	enum enMode { EmptyMode = 0, UpdateMode };
	
	enMode _Mode;

	string _Country;
	string _CurrencyCode;
	string _CurrencyName;
	float _Rate;


public:


	clsCurrency(enMode Mode, string Country, string CurrencyCode, string CurrencyName, float Rate) {
		_Mode = Mode;
		_Country = Country;
		_CurrencyCode = CurrencyCode;
		_CurrencyName = CurrencyName;
		_Rate = Rate;
	}


	static string _ConvertCurrencyObjToLine(const clsCurrency &Currency,string Sperater) {

		string Line = "";

		Line += Currency._Country + Sperater
			+ Currency._CurrencyCode + Sperater
			+ Currency._CurrencyName + Sperater
			+ to_string(Currency._Rate);

		return Line;
	}



	static clsCurrency _ConvertLineToCurrencyObj(string Line,string Sperator="#//#") {

		vector<string>vLine = clsString::Split(Line, Sperator);

		return clsCurrency(enMode::UpdateMode, vLine[0], vLine[1], vLine[2], stof(vLine[3]));

	}



	static string _LoadLineCurrencyDataFromFile() {

		fstream MyFile;
		MyFile.open("Currency.txt", ios::in);

		if (MyFile.is_open()) {
			string Line;
			while (getline(MyFile,Line)) {
				if (Line != "") {
					return Line;
				}
			}
			MyFile.close();
		}
		return "Empty!";
	}



	static vector<clsCurrency> _LoadVectorCurrencyDataFromFile() {

		vector<clsCurrency>vCurrency;

		fstream MyFile;
		MyFile.open("Currency.txt", ios::in);

		if (MyFile.is_open()) {
			string Line;
			while (getline(MyFile, Line)) {
				if (Line != "") {
					vCurrency.push_back(_ConvertLineToCurrencyObj(Line, "#//#"));
				}
			}
			MyFile.close();
		}
		return vCurrency;
	}



	

	void _SaveCurrencyDataToFile(vector<clsCurrency>vCurrency) {

		fstream MyFile;
		MyFile.open("Currency.txt", ios::out );

		if (MyFile.is_open()) {
			for (clsCurrency s : vCurrency) {
				MyFile << _ConvertCurrencyObjToLine(s, "#//#") << endl;
			}
			MyFile.close();
		}

	}



	void _Update() {

		vector<clsCurrency>vCurrency = _LoadVectorCurrencyDataFromFile();
		
		
		for (clsCurrency &s : vCurrency) {
			if (s._CurrencyCode == this->_CurrencyCode) {
				s = *this;
				break;
			}
		}
			_SaveCurrencyDataToFile(vCurrency);

	}



	static clsCurrency _GetEmptyCurrency() {
		return clsCurrency(enMode::EmptyMode, "", "", "", 0);
	}


	public:

		bool IsEmpty() {
			return (_Mode == enMode::EmptyMode);
		}


		void UpdateRate(float NewRate) {
			_Rate = NewRate;
			_Update();
		}


		static bool IsCurrencyExistByCurrencyCode(string CurrencyCode)
		{
			clsCurrency C1 = clsCurrency::FindByCode(CurrencyCode);
			return (!C1.IsEmpty());

		}

		static bool IsCurrencyExistByCountry(string Country)
		{
			clsCurrency C1 = clsCurrency::FindByCountry(Country);
			return (!C1.IsEmpty());

		}


		string Country()
		{
			return _Country;
		}


		string CurrencyCode()
		{
			return _CurrencyCode;
		}


		string CurrencyName()
		{
			return _CurrencyName;
		}


		float Rate()
		{
			return _Rate;
		}




		static clsCurrency FindByCode(string CurrencyCode) {

			CurrencyCode = clsString::UpperAllString(CurrencyCode);

			vector<clsCurrency>vCurrency = _LoadVectorCurrencyDataFromFile();  

			for (clsCurrency c : vCurrency) {
				if (clsString::UpperAllString(c.CurrencyCode()) == CurrencyCode) {
					return c;
				}

			}
			return _GetEmptyCurrency();
		}



		static clsCurrency FindByCountry(string Country) {
		
			Country = clsString::UpperAllString(Country);

			vector<clsCurrency>vCurrency = _LoadVectorCurrencyDataFromFile();

			for (clsCurrency c : vCurrency) {
				if (clsString::UpperAllString(c.Country()) == Country) {
					return c;
				}
			}
			return _GetEmptyCurrency();
		}


		float ConvertToUSD(float Amount)	{
			return (float)(Amount / Rate());
		}



		float ConvertToOtherCurrency(float Amount, clsCurrency Currency2)	{
			float AmountInUSD = ConvertToUSD(Amount);

			if (Currency2.CurrencyCode() == "USD")
			{
				return AmountInUSD;
			}

			return (float)(AmountInUSD * Currency2.Rate());

		}



};


