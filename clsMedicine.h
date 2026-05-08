
#pragma once
#include <iostream>
#include <string>
#include <limits>

using namespace std;

class clsMedicine
{
private:
    string _MedicineName;
    short _Quantity;
    double _Price;
    bool _MarkForDelete =false;

    enum enMode { enAddnew, enSearch, enUpdate, enOrder, enEmpty };
    enMode _Mode;


    static string _ConvertMedicineObjectToLine(clsMedicine Medicine, string sperator = "#//#")
    {
        string stMedicineRecord = "";

        stMedicineRecord += Medicine._MedicineName + sperator;
        stMedicineRecord += to_string(Medicine._Quantity) + sperator;
        stMedicineRecord += to_string(Medicine._Price);


        return stMedicineRecord;

    }

    static vector<clsMedicine> _LoadMedicineDataFromFile()
    {
        vector<clsMedicine>vMedicines;
        fstream MyFile;
        MyFile.open("Medicines.txt", ios::in);

        if (MyFile.is_open())
        {
            string Line;

            while (getline(MyFile, Line))
            {
                clsMedicine Medicine = _ConvertLineToMedicineObject(Line);
                vMedicines.push_back(Medicine);
            }

            MyFile.close();

        }

        return vMedicines;
    }


    static void _SaveMedicineDataToFile(vector<clsMedicine>vMedicines)
    {
        fstream MyFile;
        MyFile.open("Medicines.txt", ios::out);//overWrite

        string DataLine;

        if (MyFile.is_open())
        {
            for (clsMedicine& M : vMedicines)
            {
                if(M._MarkForDelete==false)
                {
                    DataLine = _ConvertMedicineObjectToLine(M);
                    MyFile << DataLine << endl;
                }
            }
            MyFile.close();
        }

    }


    static clsMedicine _ConvertLineToMedicineObject(string Line, string Separator = "#//#")
    {
        vector<string>vMedicineData;
        vMedicineData = clsString::Split(Line, Separator);

        return clsMedicine(enSearch, vMedicineData[0], stoi(vMedicineData[1]), stoi(vMedicineData[2]));

    }


    static clsMedicine _GetEmptyMedicineObject()
    {
        return clsMedicine(enEmpty, "", 0, 0);
    }


    void _Update()
    {
        vector<clsMedicine>vMedicines;
        vMedicines = _LoadMedicineDataFromFile();

        for (clsMedicine& M : vMedicines)
        {
            if (M.MedicineName == GetMedicineName())
            {
                M = *this;
                break;
            }
        }
        _SaveMedicineDataToFile(vMedicines);

    }

    void _AddDataLineToFile(string stDataLine)
    {
        fstream MyFile;
        MyFile.open("Medicines.txt", ios::out | ios::app);

        if (MyFile.is_open())
        {
            MyFile << stDataLine << endl;
            MyFile.close();
        }

    }

    void _AddNew()
    {
        _AddDataLineToFile(_ConvertMedicineObjectToLine(*this));
    }


public:


    clsMedicine(enMode Mode, string MedicineName, short Quantity, double Price)
    {
        _MedicineName = MedicineName;
        _Quantity = Quantity;
        _Price = Price;
        _Mode = Mode;
    }


    clsMedicine()
    {

    }


    void SetMedicineName(string  MedicineName)
    {
        _MedicineName = MedicineName;
    }

    string GetMedicineName()
    {
        return _MedicineName;
    }

    __declspec(property(put = SetMedicineName, get = GetMedicineName))string MedicineName;

    void SetQuantity(short Quantity)
    {
        _Quantity = Quantity;
    }

    short GetQuantity()
    {
        return _Quantity;
    }

    __declspec(property(put = SetQuantity, get = GetQuantity))short Quantity;

    void SetPrice(double Price)
    {
        _Price = Price;
    }

    double GetPrice()
    {
        return _Price;
    }

    __declspec(property(put = SetPrice, get = GetPrice))double Price;


    bool IsEmpty()
    {
        return (_Mode == enMode::enEmpty);
    }

    static clsMedicine Search(string MedicineName)
    {
        vector<clsMedicine>vMedicine;

        fstream MyFile;
        MyFile.open("Medicines.txt", ios::in);

        if (MyFile.is_open())
        {
            string Line;
            while (getline(MyFile, Line))
            {
                clsMedicine Medicine = _ConvertLineToMedicineObject(Line);
                if (Medicine._MedicineName == MedicineName)
                {
                    MyFile.close();
                    return Medicine;
                }
                vMedicine.push_back(Medicine);
            }
            MyFile.close();
        }

        return _GetEmptyMedicineObject();
    }


    static clsMedicine GetNewMedicineObject(string MedicineName)
    {
        return clsMedicine(enMode::enAddnew, MedicineName, 0, 0);
    }

    static bool IsMedicineExist(string MedicineName)
    {
        clsMedicine Medicine = clsMedicine::Search(MedicineName);
        return (!Medicine.IsEmpty());
    }


    enum enSaveResults { svFailedEmptyObject = 0, svSucceeded = 1, svFailedMedicineNameExists = 2 };

    enSaveResults Save()
    {
        switch (_Mode)
        {
        case enMode::enEmpty:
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

        case enMode::enAddnew:
        {
            if (IsMedicineExist(_MedicineName))
            {
                return enSaveResults::svFailedMedicineNameExists;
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


    static vector<clsMedicine>GetAllMedicine()
    {
        return _LoadMedicineDataFromFile();
    }

    bool Delete()
    {
        vector<clsMedicine>_vMedicine;
        _vMedicine = _LoadMedicineDataFromFile();

        for (clsMedicine& M : _vMedicine)
        {
            if (M.GetMedicineName() == _MedicineName)
            {
                M._MarkForDelete = true;
                break;
            }

        }
        _SaveMedicineDataToFile(_vMedicine);

        *this = _GetEmptyMedicineObject();
        return true;

    }

};