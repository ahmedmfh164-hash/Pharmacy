#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>
#include <string>
#include <climits>
#include <cctype>
#include<fstream>
#include"clsString.h"
#include"clsLocations.h"

using namespace std;

class clsPharmacy
{
private:

    string _PharmacyName;
    string _Address;
    double _x, _y;
    string _MediciniesNames;

    const double PI = 3.141592653589793;

    string Normalize(const string& s)
    {
        string result;

        for (char c : s)
        {
            if (isalnum(static_cast<unsigned char>(c)) || c == ' ')
                result += tolower(static_cast<unsigned char>(c));
        }

        return result;
    }

    int Levenshtein(const string& a, const string& b)
    {
        int n = a.size();
        int m = b.size();

        vector<vector<int>> dp(n + 1, vector<int>(m + 1));

        for (int i = 0; i <= n; i++)
            dp[i][0] = i;

        for (int j = 0; j <= m; j++)
            dp[0][j] = j;

        for (int i = 1; i <= n; i++)
        {
            for (int j = 1; j <= m; j++)
            {
                if (a[i - 1] == b[j - 1])
                    dp[i][j] = dp[i - 1][j - 1];
                else
                    dp[i][j] = 1 + min(min(dp[i - 1][j], dp[i][j - 1]), dp[i - 1][j - 1]);
            }
        }

        return dp[n][m];
    }

    struct Pharmacy;

    static Pharmacy _ConvertLineToPharmacy(string line, string Separator = "#//#")
    {
        vector<string> data = clsString::Split(line, Separator);

        Pharmacy Ph;

        Ph.name = data[0];
        Ph.address = data[1];
        Ph.medicines = data[2];

        return Ph;
    }


    static vector<Pharmacy> _LoadPharmacesDataFromFile()
    {
        vector<Pharmacy>vPharmacies;
        fstream MyFile;
        MyFile.open("Phamacies.txt", ios::in);

        if (MyFile.is_open())
        {
            string Line;

            while (getline(MyFile, Line))
            {
                Pharmacy Pharmacy = _ConvertLineToPharmacy(Line);
                vPharmacies.push_back(Pharmacy);
            }

            MyFile.close();

        }

        return vPharmacies;
    }


public:

    clsPharmacy(string PharmacyName, string Address, double x, double y, string MediciniesName)
    {
        _PharmacyName = PharmacyName;
        _Address = Address;
        _x = x;
        _y = y;
        _MediciniesNames = MediciniesName;
    }


    clsPharmacy()
    {

    }

    void SetPharmacyName(string  PharmacyName)
    {
        _PharmacyName = PharmacyName;
    }

    string GetPharmacyName()
    {
        return _PharmacyName;
    }

    __declspec(property(put = SetPharmacyName, get = GetPharmacyName))string PharmacyName;

    void SetMediciniesNames(string MediciniesNames)
    {
        _MediciniesNames = MediciniesNames;
    }

    string GetMediciniesNames()
    {
        return _MediciniesNames;
    }

    __declspec(property(put = SetMediciniesNames, get = GetMediciniesNames))string MediciniesNames;

    void SetAddress(string Address)
    {
        _Address = Address;
    }

    string GetAddress()
    {
        return _Address;
    }

    __declspec(property(put = SetAddress, get = GetAddress))string Address;


    struct Location
    {
        string address;
        double lat;
        double lng;
    };

    

    struct Pharmacy
    {
        string name;
        string address;
        string medicines;
    };

    vector<Pharmacy> pharmacies = _LoadPharmacesDataFromFile();


    bool GetCoordinates(const string& address, double& lat, double& lng)
    {
        string input = Normalize(address);

        int bestDist = INT_MAX;
        int bestIndex = -1;

        auto locations = clsLocation::GetAllLocations();

        for (int i = 0; i < locations.size(); i++)
        {
            string locName = Normalize(locations[i].address);
            int dist = Levenshtein(input, locName);

            if (dist < bestDist)
            {
                bestDist = dist;
                bestIndex = i;
            }
        }

        if (bestIndex != -1)
        {
            int maxLen = locations[bestIndex].address.size();
            int threshold = max(2, maxLen / 4);

            if (bestDist <= threshold)
            {
                lat = locations[bestIndex].lat;
                lng = locations[bestIndex].lng;
                return true;
            }
        }

        return false;
    }

    double ToRad(double d)
    {
        return d * PI / 180.0;
    }

    double GetDistance(double lat1, double lon1, double lat2, double lon2)
    {
        double R = 6371;

        double dLat = ToRad(lat2 - lat1);
        double dLon = ToRad(lon2 - lon1);

        double a =
            sin(dLat / 2) * sin(dLat / 2) +
            cos(ToRad(lat1)) * cos(ToRad(lat2)) *
            sin(dLon / 2) * sin(dLon / 2);

        double c = 2 * atan2(sqrt(a), sqrt(1 - a));

        return R * c;
    }

    bool IsMedicineMatch(const string& userInput, const string& medicineName)
    {
        string a = Normalize(userInput);
        string b = Normalize(medicineName);

        if (a.find(b) != string::npos || b.find(a) != string::npos)
            return true;

        return a.find(b) != string::npos;
    }

    void FindNearestPharmacy(const string& userAddress, const string& medicine)
    {
        double userLat, userLng;

        if (!GetCoordinates(userAddress, userLat, userLng))
        {
            cout << "Address not found in system!\n";
            return;
        }

        double minDist = 1e9;
        int bestIndex = -1;


        auto all = GetAllPharmacies();

        for (int i = 0; i < all.size(); i++)
        {
            bool found = false;

            vector<string> Medicines = clsString::Split(all[i].medicines, ",");

            for (const string& m : Medicines)
            {
                if (IsMedicineMatch(medicine, m))
                {
                    found = true;
                    break;
                }
            }

            if (found)
            {
                double lat, lng;

                if (!GetCoordinates(all[i].address, lat, lng))
                    lat = 31.131;
                lng = 33.803;

                double dist = GetDistance(userLat, userLng, lat, lng);

                if (dist < minDist)
                {
                    minDist = dist;
                    bestIndex = i;
                }
            }
        }

        if (bestIndex == -1)
        {
            cout << "No pharmacy has this medicine\n";
        }
        else
        {
            cout << "\nNearest Pharmacy:\n";
            cout << "Name: " << all[bestIndex].name << endl;
            cout << "Address: " << all[bestIndex].address << endl;
            cout << "Distance: " << minDist << " km\n";
        }
    }


    static const vector<Pharmacy>& GetAllPharmacies()
    {
        static vector<Pharmacy> vPharmacies;

        if (vPharmacies.empty())
        {
            vPharmacies = _LoadPharmacesDataFromFile();
        }

        return vPharmacies;
    }


};
