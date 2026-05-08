#pragma once
#include<iostream>
#include"clsScreen.h";
#include"clsPatient.h";
#include"Global.h"
#include"clsMainPharmacySystem.h"
#include"clsSignUp.h"
#include<Windows.h>

using namespace std;

class clsLoginScreen :clsScreen
{
private:
    static int initialChoice;
    static bool loggedIn;

    static short _ReadOption()
    {
        short Choice;
        clsUtil::SetColor(11);
        cout << setw(30) << left << "" << "[1] Sign Up (Create account and enter system)\n\n";
        cout << setw(30) << left << "" << "[2] Login (If you already have account)\n\n";

        clsUtil::SetColor(1);
        cout << setw(30) << left << "" << "Choose what do you want to do [1 to 2] ? ";
        Choice = clsInputValidate::ReadShortNumberBetween(1, 2, "\nEnter Number between [1 to 2] ? ");
        return Choice;
    }

    static bool _Login()
    {
        switch ((_ReadOption()))
        {
        case 1:
        {
            system("cls");
            _DrawScreenHeader("\t      Sign Up Screen");
            clsSignUp::AddNewPatient();
            cout << "\nAccount created! Entering system... 🔓\n";
            Sleep(2000);
            clsPharmacySystem::ShowMainMenueScreen();
            return true;
        }
        case 2:
        {
            system("cls");
            _DrawScreenHeader("\t       Login Screen");

            bool LoginFailed = false;
            short TrialsFailed = 3;

            string Username, Password;
            do
            {
                clsUtil::SetColor(1);
                if (LoginFailed)
                {
                    TrialsFailed--;
                    cout << "\nInvalid Username/Password!\n";
                    cout << "You Have " << TrialsFailed << " Trials To Logic .\n";
                    if (TrialsFailed == 0)
                    {
                        cout << "\nYour are Locked after 3 failed trails.\n";
                        return false;
                    }
                }
                cout << "\nEnter Username ? ";
                clsUtil::SetColor(3);
                cin >> Username;
                clsUtil::SetColor(1);
                cout << "\nEnter Password ? ";
                clsUtil::SetColor(3);
                cin >> Password;

                CurrentPatient = clsPatient::Find(Username, Password);

                LoginFailed = CurrentPatient.IsEmpty();
            } while (LoginFailed);

            CurrentPatient.RegisterLogin();
            clsPharmacySystem::ShowMainMenueScreen();
            return true;

        }
        default:
            system("cls");
            _Login();
        }

        return false;
    }

public:

    static bool ShowLogicScreen()
    {
        _DrawScreenHeader("\t     Pharmacy System");
        return _Login();

    }





};

