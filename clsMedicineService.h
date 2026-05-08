#pragma once
#include "clsMedicine.h"
#include"Global.h"
#include <vector>
#include"clsScreen.h"
#include"clsInputValidate.h"
#include"clsPharmacies.h"

class clsMedicineService :public clsScreen
{

private:

    static void _ReadNewMedicine(clsMedicine& Medicine)
    {

        cout << "\nEnter Quantity: ";
        Medicine.Quantity = clsInputValidate::ReadShortNumber();

        cout << "\nEnter Price: ";
        Medicine.Price = clsInputValidate::ReadIntNumber();
    }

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

    clsMedicineService()
    {

    }

    static void AddNewMedicine()
    {
        _DrawScreenHeader("\t\tAdd Medicine");

        cout << "\nEnter Medicine Name?";
        string MedicineName = clsInputValidate::ReadString();

        while (clsMedicine::IsMedicineExist(MedicineName))
        {
            clsUtil::SetColor(1);
            cout << "\nMedicine Name Is Already User, Choose another one : ";
            clsUtil::SetColor(3);
            MedicineName = clsInputValidate::ReadString();
        }

        clsMedicine NewMedicine = clsMedicine::GetNewMedicineObject(MedicineName);

        _ReadNewMedicine(NewMedicine);

        clsMedicine::enSaveResults SaveResult;

        SaveResult = NewMedicine.Save();

        switch (SaveResult)
        {
        case clsMedicine::enSaveResults::svSucceeded:
        {
            cout << "\nMedicine Added Successfully :✅\n";
            _PrintMedicine(NewMedicine);
            break;
        }
        case clsMedicine::enSaveResults::svFailedEmptyObject:
        {
            cout << "\nError Medicine was not saved because it's Empty.";
            break;
        }
        case clsMedicine::enSaveResults::svFailedMedicineNameExists:
        {
            cout << "\nFailed Medicine Name Is Already Found.";
            break;
        }
        }

    }

    static void Search()
    {
        _DrawScreenHeader("\t\tSearch Medicine");
        cout << "\nEnter Medicine Name: ";

        string MedicineName = clsInputValidate::ReadString();

        clsMedicine Medicine = clsMedicine::Search(MedicineName);

        if (Medicine.IsEmpty())
        {
            cout << "\n\nMedicine is not found!";
            return;
        }

        _PrintMedicine(Medicine);



    }

    static void Order()
    {
        char AddMore = 'y';

        do
        {
            system("cls");

            _DrawScreenHeader("\t      Order Medicine");

            cout << "\nEnter Name Order: ";
            string MedicineName = clsInputValidate::ReadString();

            string Message = "\n\nDo You Want To Order Again ? [Y/N] ? ";

            while (!clsMedicine::IsMedicineExist(MedicineName))
            {
                cout << "\n\nThis Medication is not available in our system.";
                cout << Message;
                cin >> AddMore;

                if (tolower(AddMore) == 'y')
                {
                    cout << "\nEnter Name Order: ";
                    MedicineName = clsInputValidate::ReadString();
                }
                else
                    break;

            }

            if (tolower(AddMore) == 'n')
                break;

            cout << "\nEnter Quantity: ";
            short Quantity = clsInputValidate::ReadShortNumber();

            clsMedicine Medicine = clsMedicine::Search(MedicineName);


            if (Medicine.Quantity >= Quantity)
            {
                cout << "\nDone .\n";
                _PrintMedicine(Medicine);
                cout << "\nQuantity Price = " << Medicine.Price * Quantity << " EGP" << endl;

                string address;
                double userX, userY;

                cout << "\nEnter your address: ";
                cin.ignore();
                getline(cin, address);

                clsPharmacy nearest;

                nearest.FindNearestPharmacy(address, MedicineName);

                cout << Message;
                cin >> AddMore;
            }
            else
                cout << "\nQuantity Not enough! \n";

        } while (tolower(AddMore) == 'y');


    }



};







  