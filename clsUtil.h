#pragma once
#include<iostream>
#include<string>
#include "clsDate.h"

using namespace std;

class clsUtil{

public:

	enum enCharType { SmallLetter = 1, CapitalLetter = 2, Digit = 3, MixChar = 4, SpecialCharacter = 5 };
	
	static void Srand() {
		srand((unsigned)time(NULL));
	}

	static int RandomNumber(int From, int To) {

		return ( rand() % (To - From + 1) + From );

	}

	static char GetRandomCharacter(enCharType CharType) {

		if (CharType == enCharType::MixChar) CharType = enCharType(RandomNumber(1, 3));

		switch (CharType) {

		case (enCharType::SmallLetter):return char(RandomNumber(97, 122));
			break;

		case (enCharType::CapitalLetter): return char(RandomNumber(65, 90));
			break;

		case (enCharType::SpecialCharacter): return char(RandomNumber(33, 47));
			break;

		case (enCharType::Digit): return char(RandomNumber(48, 57));
			break;

		default:
			return char(RandomNumber(65, 90));
			break;

		}

	}


	static  string GenerateWord(enCharType CharType, short Length) {

		string Word;
		for (int i = 0; i < Length; i++)
		{
			Word += GetRandomCharacter(CharType);
		}
		return Word;
	}


	static string  GenerateKey(enCharType CharType = CapitalLetter) {

		string Key;

		for (int i = 0; i < 4; i++)
		{
			Key += GenerateWord(CharType, 4) + "-";
		}
		return Key.substr(0, Key.length() - 1);
	}

	static void GenerateKeys(short NumberOfKeys, enCharType CharType) {

		for (int i = 0; i < NumberOfKeys; i++)
		{
			cout << "Key [ " << i << "] : " << GenerateKey(CharType) << endl;
		}

	}


	static void FillArrayWithRandomNumbers(int arr[100], int arrLength, int From, int To) {

		for (int i = 0; i < arrLength; i++)
		{
			arr[i] = RandomNumber(From, To);
		}

	}

	static void FillArrayWithRandomWords(string arr[100], int arrLength, enCharType CharType, short Wordlength) {

		for (int i = 0; i < arrLength; i++)
		{
			arr[i] = GenerateWord(CharType, Wordlength);
		}

	}


	static void FillArrayWithRandomKeys(string arr[100], int arrLength, enCharType CharType)
	{
		for (int i = 0; i < arrLength; i++)
			arr[i] = GenerateKey(CharType);
	}


	static  void Swap(int& A, int& B) {

		int temp = A;
		A = B;
		B = temp;

	}

	static  void Swap(bool& A, bool& B)
	{
		bool Temp;

		Temp = A;
		A = B;
		B = Temp;
	}


	static  void Swap(char& A, char& B)
	{
		char Temp;

		Temp = A;
		A = B;
		B = Temp;
	}

	static  void Swap(string& A, string& B)
	{
		string Temp;

		Temp = A;
		A = B;
		B = Temp;
	}

	static  void Swap(clsDate& A, clsDate& B)
	{
		clsDate::SwapDates(A, B);

	}

	static  void ShuffleArray(int arr[100], int arrLength) {

		for (int i = 0; i < arrLength; i++)
		{
			swap(arr[RandomNumber(0, arrLength - 1)], arr[RandomNumber(0, arrLength - 1)]);
		}

	}


	static  void ShuffleArray(string arr[100], int arrLength) {

		for (int i = 0; i < arrLength; i++)
		{
			swap(arr[RandomNumber(0, arrLength - 1)], arr[RandomNumber(0, arrLength - 1)]);
		}

	}

	static string  Tabs(short NumberOfTabs) {

		string tab = "";
		for (int i = 0; i < NumberOfTabs; i++)
		{
			tab += "\t";
		}
		return tab;
	}

	static string  EncryptText(string Text, short EncryptionKey) {

		for (int i = 0; i < Text.length(); i++)
		{
			Text[i] = char (Text[i] +EncryptionKey);
		}
		return Text;
	}

	static string  DecryptText(string Text, short EncryptionKey) {

		for (int i = 0; i < Text.length(); i++)
		{
			Text[i] = char(Text[i] - EncryptionKey);
		}
		return Text;
	}

	static string NumberToText(int no) {

		if (no == 0) return "";

		if (no >= 1 && no <= 19) {

			string arr[] = { "", "One","Two","Three","Four","Five","Six","Seven",
	   "Eight","Nine","Ten","Eleven","Twelve","Thirteen","Fourteen",
	   "Fifteen","Sixteen","Seventeen","Eighteen","Nineteen" };
         
			return arr[no] + " ";

		}

		if (no >= 20 && no <= 99) {
			string arr[] = { "","","Twenty","Thirty","Forty","Fifty","Sixty","Seventy","Eighty","Ninety" };
			return arr[no / 10] + " " + NumberToText(no % 10);
		}

		if (no >= 100 && no <= 999) {

			return NumberToText(no / 100) + "Hundred" + NumberToText(no % 100);

		}

		if (no >= 1000 && no <= 999999) {
			return NumberToText(no / 1000) + "Thousand" + NumberToText(no % 1000);
		}

		if (no >= 1000000 && no <= 999999999) {
		return	NumberToText(no / 1000000) + "Million" + NumberToText(no % 1000000);
		}

		else
		{
			return NumberToText(no / 1000000000) + "Billions " + NumberToText(no % 1000000000);
		}

	}




};
