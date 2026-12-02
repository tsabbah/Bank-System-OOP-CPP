#include <iostream>
#include "clsBankClient.h"
#include "clsInputValidate.h"
#include "clsUtil.h"
#include <iomanip>
#include "clsClientListScreen.h"
#include "clsMainScreen.h"
#include "clsTransactionScreen.h"
#include "clsManageUsersScreen.h"
#include "clsListUsersScreen.h"
#include "clsLoginScreen.h"
#include "clsLoginHistory.h"
#include "clsTransferScreen.h"
#include "clsTransferHistory.h"
#include "clsCurrencyScreen.h"

using namespace std;

int main()

{

	while (true) {
		if (!clsLoginScreen::ShowLoginScreen()) {
			break;
		}
	}

	system("pause>0");	
	return 0;
}

