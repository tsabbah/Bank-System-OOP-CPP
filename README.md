# Bank System (C++ OOP)

A console banking application written in C++ using Object-Oriented Programming (encapsulation, inheritance, abstraction and static members). Data is stored in plain text files.

## Features

- **Login system** with user permissions and login history
- **Clients:** list, add, delete, update and find clients
- **Transactions:** deposit, withdraw, total balances, transfer between accounts and transfer history
- **Manage users:** list, add, delete, update and find users, each with their own permissions
- **Currency exchange:** list currencies, find a currency, update exchange rates and a currency calculator

## Project structure

| Layer | Classes |
|---|---|
| Core | `clsPerson`, `clsBankClient`, `clsUser`, `clsCurrency`, `clsLoginHistory`, `clsTransferHistory` |
| Screens (UI) | `clsScreen` (base class), `clsMainScreen`, `clsLoginScreen`, `clsTransactionScreen`, `clsManageUsersScreen`, `clsCurrencyScreen` and the other `cls*Screen` classes |
| Libraries | `clsString`, `clsDate`, `clsUtil`, `clsInputValidate` |

Data files: `Clients.txt`, `Users.txt`, `Currency.txt`, `LoginHistory.txt`, `TransferHistory.txt`.

## How to run

1. Open `ProjBanckOOP.sln` in Visual Studio (2019 or later) on Windows.
2. Build and run (`Ctrl + F5`).
3. Log in with a user from `Users.txt`; for example, username `admin` with password `000` (passwords are stored encrypted in the file).

> Built with MSVC (it uses `__declspec(property)` and `system("cls")`), so it targets Windows and Visual Studio.
