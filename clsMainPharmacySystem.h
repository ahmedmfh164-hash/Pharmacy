#pragma once
#include "clsMedicineService.h"
#include"clsUtil.h"
#include"clsInputValidate.h"
#include"clsScreen.h"
#include"clsMedicinesList.h"
#include"clsPatientInfo.h"
#include"clsDeleteMedicine.h"
#include"clsDeleteAccount.h"
#include<windows.h>

class clsPharmacySystem:public clsScreen
{
private:


   enum enMainMenueOptions{enAllMedicine=1,enAdd=2,enSearch=3,enDeleteMedicine=4,enOrder=5, enPatientInfo=6,enDeleteAccount=7};

   static short _ReadTransactionsMenueOption()
   {
       clsUtil::SetColor(1);
       cout << setw(37) << left << "" << "\nChoose what do you want to do [1 to 8] ? ";
       short Choice = clsInputValidate::ReadShortNumberBetween(1, 8, "Enter Number between 1 to 8");
       return Choice;
   }

   static void _GoBackToMainMenue()
   {
       clsUtil::SetColor(6);
       cout << setw(37) << left << "" << "\n\tPress any key to go back to main menue...\n";
       system("pause>0");
       ShowMainMenueScreen();
   }

    static void _PerformOptions(enMainMenueOptions choice)
    {
        switch (choice)
        {

        case enMainMenueOptions::enAllMedicine:
            system("cls");
            clsAllMedicine::ShowClientsList();
            _GoBackToMainMenue();
            break;

        case enMainMenueOptions::enAdd:
            system("cls");
            clsMedicineService::AddNewMedicine();
            _GoBackToMainMenue();
            break;

        case enMainMenueOptions::enSearch:
            system("cls");
            clsMedicineService::Search();
            _GoBackToMainMenue();
            break;

        case enMainMenueOptions::enDeleteMedicine:
            system("cls");
            clsDeleteMedicine::ShowDeleteMedicineScreen();
            _GoBackToMainMenue();
            break;

        case enMainMenueOptions::enOrder:
            clsMedicineService::Order();
            _GoBackToMainMenue();
            break;
        
        case enMainMenueOptions::enPatientInfo:
            system("cls");
            clsPatientInfo::ShowPatientInfo();
            _GoBackToMainMenue();
            break;

        case enMainMenueOptions::enDeleteAccount:
            system("cls");
            clsDeleteAccount::ShowDeleteAccountScreen();
            if (clsPatient::IsAccountExist(CurrentPatient.UserName, CurrentPatient.Password))
            {
                _GoBackToMainMenue();
            }

            Sleep(2000);
            system("cls");
            break;
       
        case 8: 
            system("cls");
            break;

        }
    }

public:

    static void ShowMainMenueScreen()
    {

        system("cls");
        _DrawScreenHeader("\t\tMain Screen");

        cout << setw(29) << left << "" << "==================================================================\n";
        cout << setw(31) << left << "" << "\t\t\t     Main Menue Screen\n";
        cout << setw(29) << left << "" << "==================================================================\n";
        clsUtil::SetColor(2);
        cout << setw(35) << left << "" << "\t\t[1] Medicines List.\n";
        cout << setw(35) << left << "" << "\t\t[2] Add Medicine.\n";
        cout << setw(35) << left << "" << "\t\t[3] Search Medicine.\n";
        cout << setw(35) << left << "" << "\t\t[4] Delete Medicine.\n";
        cout << setw(35) << left << "" << "\t\t[5] Order Medicine.\n";
        cout << setw(35) << left << "" << "\t\t[6] Patient Info.\n";
        cout << setw(35) << left << "" << "\t\t[7] Delete Account.\n";
        cout << setw(35) << left << "" << "\t\t[8] Logout.\n";
        clsUtil::SetColor(11);
        cout << setw(29) << left << "" << "==================================================================\n\n";

        _PerformOptions((enMainMenueOptions)_ReadTransactionsMenueOption());


    }

      

};