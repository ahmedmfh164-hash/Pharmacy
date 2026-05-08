#pragma warning(disable:4996)
#pragma once
#include<iostream>
#include<string>
#include<vector>
#include "clsString.h"
#include<windows.h>
#include<iomanip>
#include<sstream>

class clsDate
{
private:

	short _Day = 1;
	short _Month=1;	
	short _Year=1900;

public:

	clsDate()
	{
		time_t t = time(0);
		tm* now = localtime(&t);
		_Day = now->tm_mday;
		_Month = now->tm_mon+1;
		_Year = now->tm_year + 1900;

	}

	clsDate(string sDate)
	{
		vector<string>vDate;
		vDate = clsString::Split(sDate, "/");

		_Day = stoi(vDate[0]);
		_Month = stoi(vDate[1]);
		_Year = stoi(vDate[2]);
	}

	clsDate(short Day,short Month,short Year)
	{
		_Day = Day;
		_Month = Month;
		_Year = Year;
	}


	void SetDay(short Day)
	{
		_Day = Day;
	}

	short GetDay()
	{
		return _Day;
	}

	__declspec(property(get = GetDay, put = SetDay))short Day;

	void SetMonth(short Month)
	{
		_Month = Month;
	}

	short GetMonth()
	{
		return _Month;
	}

	__declspec(property(get = GetMonth, put = SetMonth))short Month;

	void SetYear(short Year)
	{
		_Year = Year;
	}

	short GetYear()
	{
		return _Year;
	}

	__declspec(property(get = GetYear, put = SetYear))short Year;

	
	static clsDate GetSystemDate()
	{
		time_t t = time(0);
		tm* now = localtime(&t);
		short Day, Month, Year;

		Year = now->tm_year + 1900;
		Month = now->tm_mon + 1;
		Day = now->tm_mday;


		return clsDate(Day, Month, Year);
	}

	 static string GetSystemDateTimeString()
	{
		time_t t = time(0);
		tm* now = localtime(&t);
		short Day, Month, Year;

		Year = now->tm_year + 1900;
		Month = now->tm_mon + 1;
		Day = now->tm_mday;

		stringstream S;

		S << setw(2) << setfill('0') << Day << "/" << setw(2) << setfill('0') << Month
			<< "/" << setw(2) << setfill('0') << Year
			<< "  " << setw(2) << setfill('0') << now->tm_hour << ":"
			<< setw(2) << setfill('0') << now->tm_min <<
			":" << setw(2) << setfill('0') << now->tm_sec;

		return S.str();
	}

	
	 static string DateToString(clsDate Date)
	 {
		 stringstream S;

		 S << setw(2) << setfill('0') << Date.Day << "/" << setw(2) << setfill('0') << Date.Month
			 << "/" << setw(2) << setfill('0') << Date.Year;

		 return S.str();
	 }

	 string DateToString()
	 {
		 return DateToString(*this);
	 }

	 static short DayOfWeekOrder(short Day, short Month, short Year)
	 {
		 short a = (14 - Month) / 12;

		 short y = Year - a;

		 short m = Month + 12 * a - 2;

		 //san=0,mon=1,..etc
		 short d = (Day + y + (y / 4) - (y / 100) + (y / 400) + ((31 * m) / 12)) % 7;

		 return d;

	 }

	 short DayOfWeekOrder()
	 {
		 return DayOfWeekOrder(_Day, _Month, _Year);
	 }

	 static string DayShortName(short DayOrder)
	 {
		 string DayName[] = { "Sunday", "Monday", "Tuesday",
			 "Wednesday", "Thursday", "Friday","Saturday" };

		 return DayName[DayOrder];

	 }

	 static string DayShortName(short Day, short Month, short Year)
	 {
		 string DayName[] = { "Sunday", "Monday", "Tuesday",
			 "Wednesday", "Thursday", "Friday","Saturday" };

		 return DayName[DayOfWeekOrder(Day, Month, Year)];
	 }

	 string DayShortName()
	 {
		 return DayShortName(_Day, _Month, _Year);
	 }



	 static string MonthShortName(short Month)
	 {
		 string MonthName[12] = { "January" ,"February", "March", "April","May",
			 "June","July", "August","September","October","November","December" };

		 return MonthName[Month - 1];

	 }

	

};

