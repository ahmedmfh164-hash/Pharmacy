#pragma once
#include<iostream>
#include"clsScreen.h"
#include"clsInputValidate.h"
#include"clsMedicine.h"

class clsDeleteMedicine:public clsScreen
{
private:

    static void _PrintMedicine(clsMedicine Medicine)
    {
        clsUtil::SetColor(2);
        cout << "\n\n--------------------------------------";
        cout << "\n\tMedicine Card : ";
        cout << "\n--------------------------------------";
        cout << "\nMedicine Name: " << Medicine.MedicineName;
        cout << "\nQuantity     : " << Medicine.Quantity << " Tablets";
        cout << "\nPrice        : " << Medicine.Price << " EGP";
        cout << "\n--------------------------------------";

    }


public:

    static void ShowDeleteMedicineScreen()
    {
      
        _DrawScreenHeader("\tDelete Medicine Screen");

        cout << setw(8) << left << "" << "__________________________________________________________________";
        cout << "__________________________________________\n";

        string MedicineName = "";

        clsUtil::SetColor(1);
        cout << "\nplease enter Medicine Name: ";
        clsUtil::SetColor(3);
        MedicineName = clsInputValidate::ReadString();

        while (!clsMedicine::IsMedicineExist(MedicineName))
        {
            clsUtil::SetColor(1);
            cout << "\nMedicine Name is not found, choose another one : ";
            clsUtil::SetColor(3);
            MedicineName = clsInputValidate::ReadString();
        }


        clsMedicine Medicine = clsMedicine::Search(MedicineName);
        _PrintMedicine(Medicine);

        clsUtil::SetColor(1);
        cout << "\nAre you sure you want to delete this medicine ? [Y/N]? ";

        clsUtil::SetColor(3);
        char Answer = 'n';
        cin >> Answer;

        if (tolower(Answer) == 'y')
        {
            if (Medicine.Delete())
            {
                clsUtil::SetColor(1);
                cout << "\nMedicine Deleted Successfully:-)\n";
                _PrintMedicine(Medicine);

            }

        }

    }









};

