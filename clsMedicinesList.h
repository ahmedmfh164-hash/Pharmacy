
#pragma once
#include<iostream>
#include"clsScreen.h"
#include"clsMedicine.h"
#include<iomanip>
#include"clsUtil.h"
using namespace std;


class clsAllMedicine :protected clsScreen
{
private:

    static void _PrintMedicineRecord(clsMedicine Medicine)
    {
        clsUtil::SetColor(2);
        cout << setw(26) << left << "" << "| " << setw(38) << left << Medicine.MedicineName;
        cout << "| " << setw(12) << left << Medicine.Quantity;
        cout << "| " << setw(12) << left << Medicine.Price << "EGP";
    }

public:

    static void ShowClientsList()
    {

        vector<clsMedicine> vMedicines = clsMedicine::GetAllMedicine();

        string Title = "\t    Medicine List Screen";
        string SubTitle = "\t      (" + to_string(vMedicines.size()) + ") Medicines (s) ";

        _DrawScreenHeader(Title, SubTitle);

        cout << "\n" << setw(25) << left << "" << "==========================================================================\n";
        cout << setw(26) << left << "" << "| " << left << setw(38) << "Medicine Name";
        cout << "| " << left << setw(12) << "Quantity";
        cout << "| " << left << setw(12) << "Price";
        cout << "\n" << setw(25) << left << "" << "==========================================================================\n";

        if (vMedicines.size() == 0)
        {
            cout << "\n\t\t\tNo Medicines Available In the System!\n";
        }
        else
            for (clsMedicine Medicine:vMedicines)
            {
                _PrintMedicineRecord(Medicine);
                cout << endl;
            }
        clsUtil::SetColor(11);
        cout << setw(25) << left << "" << "--------------------------------------------------------------------------\n";

        cout << "\n";

    }



};
