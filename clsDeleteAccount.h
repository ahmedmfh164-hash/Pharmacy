
#pragma once
#include<iostream>
#include"clsScreen.h"
#include"clsInputValidate.h"
#include"clsPatient.h"
#include"Global.h"

class clsDeleteAccount:public clsScreen
{
private:

    static void _PrintMedicine(clsPatient Patient)
    {
        clsUtil::SetColor(2);
        cout << "\n\n--------------------------------------";
        cout << "\n\tAccount Card : ";
        cout << "\n--------------------------------------";
        cout << "\nFull Name: " << Patient.Name;
        cout << "\nUser Name: " << Patient.UserName;
        cout << "\nAge      : " << Patient.Age;
        cout << "\nPhone    : " << Patient.Phone;
        cout << "\nPassword : " << Patient.Password;
        cout << "\n--------------------------------------";

    }


public:

    static void ShowDeleteAccountScreen()
    {

        _DrawScreenHeader("\tDelete Account Screen");

        cout << setw(8) << left << "" << "__________________________________________________________________";
        cout << "__________________________________________\n";

        string Password="";

        clsUtil::SetColor(1);
        cout << "\nEnter Password: ";
        clsUtil::SetColor(3);
        Password = clsInputValidate::ReadString();

        if (!clsPatient::IsAccountExist(CurrentPatient.UserName,Password))
        {
            clsUtil::SetColor(1);
            cout << "\nUser Name/Password is incorrect! ";
            return;
        }


        clsPatient Account= clsPatient::Find(CurrentPatient.UserName,Password);
        _PrintMedicine(Account);

        clsUtil::SetColor(1);
        cout << "\nAre you sure you want to delete this Account ? [Y/N]? ";

        clsUtil::SetColor(3);
        char Answer = 'n';
        cin >> Answer;

        if (tolower(Answer) == 'y')
        {
            if (Account.DeleteAccount())
            {
                clsUtil::SetColor(1);
                cout << "\nAccount Deleted Successfully:-)\n";
                _PrintMedicine(Account);

            }

        }

    }



};

