
#pragma once
#include <iostream>
#include <string>
#include<fstream>
#include"clsString.h"
#include"clsUtil.h"
using namespace std;

class clsPatient
{
private:

    string _Name;
    short _Age;
    string _Phone;
    string _Username;
    string _Password;
    bool _MarkForDelete = false;

    enum enMode { enAddNew, enUpdate, enEmptyMode };
    enMode _Mode;


    static string _ConvertPatientObjectToLine(clsPatient Patient, string sperator = "#//#")
    {
        string stUserRecord = "";

        stUserRecord += Patient.Name + sperator;
        stUserRecord += to_string(Patient.Age) + sperator;
        stUserRecord += Patient.Phone + sperator;
        stUserRecord += Patient.UserName + sperator;
        stUserRecord += clsUtil::EncryptText(Patient.Password, 3);

        return stUserRecord;

    }

    static vector<clsPatient> _LoadPatientsDataFromFile()
    {
        vector<clsPatient>vPatient;
        fstream MyFile;
        MyFile.open("Patients.txt", ios::in);

        if (MyFile.is_open())
        {
            string Line;

            while (getline(MyFile, Line))
            {
                clsPatient Patient = _ConvertLineToPatientObject(Line);
                vPatient.push_back(Patient);
            }

            MyFile.close();

        }

        return vPatient;
    }


    static void _SavePatientDataToFile(vector<clsPatient>vPatient)
    {
        fstream MyFile;
        MyFile.open("Patients.txt", ios::out);//overWrite

        string DataLine;

        if (MyFile.is_open())
        {
            for (clsPatient& P : vPatient)
            {
                if (P._MarkForDelete == false)
                {
                    DataLine = _ConvertPatientObjectToLine(P);
                    MyFile << DataLine << endl;
                }
            }
            MyFile.close();
        }

    }


    static clsPatient _ConvertLineToPatientObject(string Line, string Separator = "#//#")
    {
        vector<string>vPatientData;
        vPatientData = clsString::Split(Line, Separator);

        return clsPatient(enUpdate, vPatientData[0], stoi(vPatientData[1]), vPatientData[2],
            vPatientData[3], clsUtil::DecryptText(vPatientData[4], 3));

    }


    static clsPatient _GetEmptyPatientObject()
    {
        return clsPatient(enEmptyMode, "", 0, "", "", "");
    }


    struct stLoginRegister;

    static stLoginRegister ConvertLineToLogin(string Line, string Separator = "#//#")
    {
        stLoginRegister LoginRegister;

        vector<string>vLoginData = clsString::Split(Line, Separator);

        LoginRegister.DateTime = vLoginData[0];
        LoginRegister.UserName = vLoginData[1];
        LoginRegister.Password = clsUtil::EncryptText(vLoginData[2], 3);


        return LoginRegister;
    }


    string _PrePareLoginRecord(string sperator = "#//#")
    {
        string LoginRecord = "";

        LoginRecord += clsDate::GetSystemDateTimeString() + sperator;
        LoginRecord += UserName + sperator;
        LoginRecord += clsUtil::DecryptText(Password, 3);

        return LoginRecord;

    }

    void _Update()
    {
        vector<clsPatient>_vPatients;
        _vPatients = _LoadPatientsDataFromFile();

        for (clsPatient& P : _vPatients)
        {
            if (P.UserName == GetUserName())
            {
                P = *this;
                break;
            }
        }
        _SavePatientDataToFile(_vPatients);

    }

    void _AddDataLineToFile(string stDataLine)
    {
        fstream MyFile;
        MyFile.open("Patients.txt", ios::out | ios::app);

        if (MyFile.is_open())
        {
            MyFile << stDataLine << endl;
            MyFile.close();
        }

    }

    void _AddNew()
    {
        _AddDataLineToFile(_ConvertPatientObjectToLine(*this));
    }


public:


    clsPatient(enMode Mode, string Name, short Age, string Phone, string UserName,
        string Password)
    {
        _Name = Name;
        _Age = Age;
        _Phone = Phone;
        _Username = UserName;
        _Password = Password;
        _Mode = Mode;
    }

    clsPatient()
    {

    }


    void SetName(string Name)
    {
        _Name = Name;
    }

    string GetName()
    {
        return _Name;
    }

    __declspec(property(put = SetName, get = GetName))string Name;

    void SetAge(short Age)
    {
        _Age = Age;
    }

    short GetAge()
    {
        return _Age;
    }

    __declspec(property(put = SetAge, get = GetAge))short Age;

    void SetPhone(string Phone)
    {
        _Phone = Phone;
    }

    string GetPhone()
    {
        return _Phone;
    }

    __declspec(property(put = SetPhone, get = GetPhone))string Phone;

    void SetUserName(string UserName)
    {
        _Username = UserName;
    }

    string GetUserName()
    {
        return _Username;
    }

    __declspec(property(put = SetUserName, get = GetUserName))string UserName;

    void SetPassword(string Password)
    {
        _Password = Password;
    }

    string GetPassword()
    {
        return _Password;
    }

    __declspec(property(put = SetPassword, get = GetPassword))string Password;


    bool IsEmpty()
    {
        return (_Mode == enMode::enEmptyMode);
    }


    static clsPatient Find(string UserName)
    {
        vector<clsPatient>vPatient;

        fstream MyFile;
        MyFile.open("Patients.txt", ios::in);

        if (MyFile.is_open())
        {
            string Line;
            while (getline(MyFile, Line))
            {
                clsPatient Patient = _ConvertLineToPatientObject(Line);
                if (Patient.GetUserName() == UserName)
                {
                    MyFile.close();
                    return Patient;
                }
                vPatient.push_back(Patient);
            }
            MyFile.close();
        }

        return _GetEmptyPatientObject();
    }

    static clsPatient Find(string UserName, string Password)
    {
        vector<clsPatient>vPatient;

        fstream MyFile;
        MyFile.open("Patients.txt", ios::in);

        if (MyFile.is_open())
        {
            string Line;
            while (getline(MyFile, Line))
            {
                clsPatient Patient = _ConvertLineToPatientObject(Line);
                if (Patient.GetUserName() == UserName && Patient.GetPassword() == Password)
                {
                    MyFile.close();
                    return Patient;
                }
                vPatient.push_back(Patient);
            }
            MyFile.close();
        }

        return _GetEmptyPatientObject();
    }

    static clsPatient GetNewPatientObject(string Username)
    {
        return clsPatient(enMode::enAddNew, "", 0, "", Username, "");
    }

    static bool IsPatientExist(string UserName)
    {
        clsPatient patient = clsPatient::Find(UserName);
        return (!patient.IsEmpty());
    }

    static bool IsAccountExist(string UserName,string Password)
    {
        clsPatient patient = clsPatient::Find(UserName,Password);
        return (!patient.IsEmpty());
    }


    enum enSaveResults { svFailedEmptyObject = 0, svSucceeded = 1, svFailedUserNameExists = 2 };

    enSaveResults Save()
    {
        switch (_Mode)
        {
        case enMode::enEmptyMode:
        {
            if (IsEmpty())
                return enSaveResults::svFailedEmptyObject;
            break;
        }

        case enMode::enUpdate:
        {
            _Update();
            return enSaveResults::svSucceeded;
            break;
        }

        case enMode::enAddNew:
        {
            if (IsPatientExist(_Username))
            {
                return enSaveResults::svFailedUserNameExists;
            }
            else
            {
                _AddNew();

                _Mode = enMode::enUpdate;
                return enSaveResults::svSucceeded;
            }
            break;
        }

        }
        return enSaveResults::svSucceeded;

    }

    struct stLoginRegister
    {
        string DateTime;
        string UserName;
        string Password;
    };

    void RegisterLogin()
    {
        string stDateLine = _PrePareLoginRecord();

        fstream MyFile;
        MyFile.open("RegisterLogin.txt", ios::out | ios::app);//overWrite

        if (MyFile.is_open())
        {
            MyFile << stDateLine << endl;

            MyFile.close();
        }

    }


    bool DeleteAccount()
    {
        vector<clsPatient>_vPatient;
        _vPatient = _LoadPatientsDataFromFile();

        for (clsPatient& M : _vPatient)
        {
            if (M.GetUserName() == _Username)
            {
                M._MarkForDelete = true;
                break;
            }

        }
        _SavePatientDataToFile(_vPatient);

        *this = _GetEmptyPatientObject();
        return true;

    }

};