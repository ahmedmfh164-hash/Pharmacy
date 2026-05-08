
#pragma once
#include"clsPatient.h"
#include<iostream>
#include"clsInputValidate.h"
#include"clsScreen.h"
#include"Global.h"

class clsSignUp:public clsScreen
{
private:



    static void _ReadData(clsPatient &Patient)
    {

        cout << "\nEnter full name: ";
        Patient.Name = clsInputValidate::ReadString();

        cout << "\nEnter Age: ";
        Patient.Age = clsInputValidate::ReadShortNumber();

        cout << "\nEnter Phone: ";
        Patient.Phone = clsInputValidate::ReadString();

        cout << "\nEnter Password: ";
        Patient.Password = clsInputValidate::ReadString();
    }

    static void _PrintPatient(clsPatient Patient)
    {
        clsUtil::SetColor(2);
        cout << "\n\n--------------------------------------";
        cout << "\nPatient Card : ";
        cout << "\n--------------------------------------";
        cout << "\nFull Name: " << Patient.Name;
        cout << "\nAge      : " << Patient.Age;
        cout << "\nPhone    : " << Patient.Phone;
        cout << "\nUser Name: " << Patient.UserName;
        cout << "\npassword : " << Patient.Password;
        cout << "\n--------------------------------------";

    }

public:

    static void AddNewPatient()
    {

        cout << "\nEnter User Name?";
        string Username = clsInputValidate::ReadString();

        while (clsPatient::IsPatientExist(Username))
        {
            clsUtil::SetColor(1);
            cout << "\nUserName Is Already User, Choose another one : ";
            clsUtil::SetColor(3);
            Username = clsInputValidate::ReadString();
        }

        clsPatient NewPatient = clsPatient::GetNewPatientObject(Username);

        _ReadData(NewPatient);

        clsPatient::enSaveResults SaveResult;

        SaveResult = NewPatient.Save();

        switch (SaveResult)
        {
        case clsPatient::enSaveResults::svSucceeded:
        {
            cout << "\n\nPatient Added Successfully :_)\n";
            _PrintPatient(NewPatient);
            CurrentPatient = clsPatient::Find(Username, NewPatient.Password);
            break;
        }
        case clsPatient::enSaveResults::svFailedEmptyObject:
        {
            cout << "\n\nError Patient was not saved because it's Empty.";
            break;
        }
        case clsPatient::enSaveResults::svFailedUserNameExists:
        {
            cout << "\n\nFailed User Name Is Already User.";
            break;
        }
        }

    }





   

};
