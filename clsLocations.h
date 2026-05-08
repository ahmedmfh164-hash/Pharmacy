#pragma once
#include<iostream>
#include<string>
#include<vector>
#include"clsString.h"
#include<fstream>

using namespace std;

class clsLocation
{
private:
    static string _ConvertLocationObjectToLine(clsLocation Location, string sperator = "#//#")
    {
        string stLocationRecord = "";

        stLocationRecord += Location.Address + sperator;
        stLocationRecord += to_string(Location.Lat) + sperator;
        stLocationRecord += to_string(Location.Lng);

        return stLocationRecord;

    }

    struct Location;

    static Location _ConvertLineToLocationObject(string Line, string Separator = "#//#")
    {
        vector<string>vLocationData;
        vLocationData = clsString::Split(Line, Separator);

        Location L;

        L.address = vLocationData[0];
        L.lat = stoi(vLocationData[1]);
        L.lng = stoi(vLocationData[2]);
        
        return L;
    }


    static vector<Location> _LoadLocationsDataFromFile()
    {
        vector<Location>vLocation;
        fstream MyFile;
        MyFile.open("Locations.txt", ios::in);

        if (MyFile.is_open())
        {
            string Line;

            while (getline(MyFile, Line))
            {
                Location Location = _ConvertLineToLocationObject(Line);
                vLocation.push_back(Location);
            }

            MyFile.close();

        }

        return vLocation;
    }


    static void _SavePatientDataToFile(vector<clsLocation>vLocation)
    {
        fstream MyFile;
        MyFile.open("Locations.txt", ios::out);//overWrite

        string DataLine;

        if (MyFile.is_open())
        {
            for (clsLocation& L : vLocation)
            {
                DataLine = _ConvertLocationObjectToLine(L);
                MyFile << DataLine << endl;
            }
            MyFile.close();
        }

    }



    static clsLocation _GetEmptyClientObject()
    {
        return clsLocation( "", 0,0);
    }

public:

    string Address;
    double Lat;
    double Lng;

    struct Location
    {
        string address;
        double lat;
        double lng;
    };

    clsLocation(string address, double lat, double lng)
    {
        Address = address;
        Lat = lat;
        Lng = lng;
    }

 
        static vector<Location> GetAllLocations()
        {
           vector<Location>locations=_LoadLocationsDataFromFile();

           return locations;
        }
    



};