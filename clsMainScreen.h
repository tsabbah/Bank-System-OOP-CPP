#pragma once
#include<iostream>
#include "clsScreen.h"
#include "clsInputValidate.h"
#include "clsClientListScreen.h"
#include "clsAddNewClientScreen.h"
#include "clsDeleteClientScreen.h"
#include "clsUpdateClientScreen.h"
#include"clsFindclientScreen.h"
#include "clsTransactionScreen.h"
#include "clsManageUsersScreen.h"
#include "clsGlobal.h"
#include "clsLoginHistory.h"
#include "clsCurrencyScreen.h"

using namespace std;

bool MExit = true;

class clsMainScreen:protected clsScreen
{

private:


	enum enMainMenueOption{
        eListClients = 1, eAddNewClient = 2, eDeleteClient = 3,
        eUpdateClient = 4, eFindClient = 5, eShowTransactionsMenue = 6,
        eManageUsers = 7, enLoginHistory=8, Currency=9, eExit = 10
    };



    static  void _GoBackToMainMenue()
    {
        cout << setw(37) << left << "" << "\n\tPress any key to go back to Main Menue...\n";

        system("pause>0");
        ShowMainMenue();
    }




    static short _ReadMainMenueOption()
    {
        cout << setw(37) << left << "" << "Choose what do you want to do? [1 to 10]? ";
        int Choice = clsInputValidate::ReadIntNumberBetween(1, 10, "Enter Number between 1 to 9? ");
        return Choice;
    }



    static void _ShowAllClientsScreen() {
        if (!CheckAccessRights(clsUser::enPermission::eAll)) {
            return;
        }

        cout << "\n Clients List Screen Will be here... \n";
        clsClientListScreen::showClientsList();
    }



    static void _ShowAddNewClientsScreen()
    {
        if (!CheckAccessRights(clsUser::enPermission::pAddNewClient)) {
            return;
        }

        cout << "\nAdd New Client Screen Will be here...\n";
        clsAddNewClientScreen::ShowAddClientScreen();

    }



    static void _ShowDeleteClientScreen()
    {
        if (!CheckAccessRights(clsUser::enPermission::pDeleteClient)) {
            return;
        }

        cout << "\nDelete Client Screen Will be here...\n";
        clsDeleteClientScreen::ShowDeleteClientScreen();
    }



    static void _ShowUpdateClientScreen() {

        if (!CheckAccessRights(clsUser::enPermission::pUpdateClients)) {
            return;
        }

        cout << "\nUpdate Client Screen will be here...\n";
        clsUpdateClientScreen::ShowUpdateClientScreen();
    }




    static void _ShowFindClientScreen() {
        if (!CheckAccessRights(clsUser::enPermission::pFindClient)) {
            return;
        }
        cout << "\n Find Client screen will be here... \n";
        clsFindclientScreen::ShowFindClientScreen();
    }



    static void _ShowTransactionsMenue(){

        if (!CheckAccessRights(clsUser::enPermission::pTranactions)) {
            return;
        }

         cout << "\nTransactions Menue Will be here...\n";
         clsTransactionScreen::ShowTransactionsMenue();

    }



    static void _ShowUsersMenue() {

        if (!CheckAccessRights(clsUser::enPermission::pManageUsers)) {
            return;
        }
        cout << "\nUser Menue Will be here...\n";
        clsManageUsersScreen::ShowManageUsersMenue();
    }



    static void _ShowLoginHistory() {

        if (!CheckAccessRights(clsUser::enPermission::pLoginHistory)) {
            return;
        }

        cout << "\nLginHistory Will be here...\n";
        clsLoginHistory::ScreenHistoryLogin();
    }
   

    static void _ShowCurrentyMenue() {

        if (!CheckAccessRights(clsUser::enPermission::pLoginHistory)) {
            return;
        }

        cout << "\nCurrenty Menue Will be here...\n";
        clsCurrencyScreen::ShowCurrencyMainMenueScreen();
    }


    static void _Logout() {

        cout << "\n Click any press to Logout : ";

        //clsLoginScreen::ShowLoginScreen();
       // CurrentUser = clsUser::Find("","");

    }










    static void _PerFromMainMenueOption(enMainMenueOption MainMenueOption) {

        switch (MainMenueOption) {

        case enMainMenueOption::eListClients:
            system("cls");
            _ShowAllClientsScreen();
            _GoBackToMainMenue();
            break;


        case enMainMenueOption::eAddNewClient:
            system("cls");
            _ShowAddNewClientsScreen();
            _GoBackToMainMenue();
            break;


        case enMainMenueOption::eDeleteClient:
            system("cls");
            _ShowDeleteClientScreen();
            _GoBackToMainMenue();
            break;

        case enMainMenueOption::eUpdateClient:
            system("cls");
            _ShowUpdateClientScreen();
            _GoBackToMainMenue();
            break;

        case enMainMenueOption::eFindClient:
            system("cls");
            _ShowFindClientScreen();
            _GoBackToMainMenue();
            break;

        case enMainMenueOption::eShowTransactionsMenue:
            system("cls");
            _ShowTransactionsMenue();
            system("pause");
            break;

        case enMainMenueOption::eManageUsers:
            system("cls");
            _ShowUsersMenue();
            system("pause");
            break;

        case enMainMenueOption::enLoginHistory:
            system("cls");
            _ShowLoginHistory();
            _GoBackToMainMenue();
            break;


        case enMainMenueOption::Currency:
            system("cls");
            _ShowCurrentyMenue();
            _GoBackToMainMenue();
            break;


        case enMainMenueOption::eExit:
            system("cls");
            MExit = false;
            _Logout();
            break;


        }

    }

public:

    static void ShowMainMenue() {

        MExit = true;

        while (MExit) {

            system("cls");
            _DrawScreenHeader("\t      (Main Screen)", "");

            cout << setw(30) << left << "\t\t\t===========================================\n";
            cout << setw(30) << left << "\t\t\t\t\tMainMenue\n";
            cout << setw(30) << left << "\t\t============================================\n";


            cout << left << setw(37) << "" << " [1] Show Client list. \n";
            cout << left << setw(37) << "" << " [2] Add New Client . \n";
            cout << left << setw(37) << "" << " [3] Delete Client . \n";
            cout << left << setw(37) << "" << " [4] Update Client info. \n";
            cout << left << setw(37) << "" << " [5] Find Client . \n";
            cout << left << setw(37) << "" << " [6] Transaction. \n";
            cout << left << setw(37) << "" << " [7] Manage Users. \n";
            cout << left << setw(37) << "" << " [8] Login History. \n";
            cout << left << setw(37) << "" << " [9] Currency. \n";
            cout << left << setw(37) << "" << " [10] Logout . \n";

            cout << setw(30) << left << "\t\t\t============================================\n";
            _PerFromMainMenueOption((enMainMenueOption)_ReadMainMenueOption());
        }
    }

};

