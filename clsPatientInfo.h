
#pragma once
#include<iostream>
#include"clsScreen.h"
#include"clsPatient.h"
#include"Global.h"

class clsPatientInfo:public clsScreen
{
private:

    static void _PrintMedicineRecord(clsPatient Patient)
    {
        clsUtil::SetColor(2);
        cout << setw(23) << left << "" << "| " << setw(20) << left << Patient.Name;
        cout << "| " << setw(15) << left << Patient.UserName;
        cout << "| " << setw(8) << left << Patient.Age;
        cout << "| " << setw(13) << left << Patient.Phone;
        cout << "| " << setw(13) << left << Patient.Password;

    }

public:

	static void ShowPatientInfo()
	{
        

        string Title = "\t    Patient Info Screen";

        _DrawScreenHeader(Title);

        cout << "\n" << setw(22) << left << "" << "================================================================================\n";
        cout << setw(23) << left << "" << "| " << left << setw(20) << "Patient Name";
        cout << "| " << left << setw(15) << "User Name";
        cout << "| " << left << setw(8) << "Age";
        cout << "| " << left << setw(13) << "Phone";
        cout << "| " << left << setw(13) << "Password";
        cout << "\n" << setw(22) << left << "" << "================================================================================\n";

        clsPatient Patient = clsPatient::Find(CurrentPatient.UserName);
        
        _PrintMedicineRecord(Patient);
                cout << endl;
            
        clsUtil::SetColor(11);
        cout << setw(22) << left << "" << "--------------------------------------------------------------------------------\n";

        cout << "\n";

	}


};

