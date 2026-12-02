#pragma once
#include<iostream>
#include "clsUser.h"
#include "clsGlobal.h"

using namespace std;

class clsScreen
{

protected:

	static void _DrawScreenHeader(string Title, string SubTitle) {

		cout << "\n\t\t\t___________________________________________";
		cout << "\n\t\t\t    " << Title;

		if (SubTitle != "") {
			cout << "   \n\t\t\t     " << SubTitle;
		}
		cout << "\n\t\t\t___________________________________________\n\n";

        cout << "\t\t\t\t\tUser: " << CurrentUser.UserName;
        cout << "\n\t\t\t\t\tDate : " << clsDate::DateToString(clsDate::GetSystemDate()) << endl << endl;

	}


    static bool CheckAccessRights(clsUser::enPermission Permission)
    {

        if (!CurrentUser.CheckAccessPermission(Permission))
        {
            cout << "\t\t\t\t______________________________________";
            cout << "\n\n\t\t\t\t  Access Denied! Contact your Admin.";
            cout << "\n\t\t\t\t______________________________________\n\n";

            cout << "\t\t\t\t\tUser: " << CurrentUser.UserName;
            cout << "\n\t\t\t\t\tDate : " << clsDate::DateToString(clsDate::GetSystemDate()) << endl << endl;

            return false;
        }
        else
        {
            return true;
        }

    }


};

