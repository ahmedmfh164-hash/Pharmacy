#pragma once
#include <iostream>
#include<iomanip>
#include<string>
#include<cstdlib>
#include<ctime>
#include<vector>
#include"clsString.h"
#include"clsDate.h"
#include<windows.h>
using namespace std;

class clsUtil
{

public:


    static string EncryptText(string Text, short EncryptionKey)
    {
        for (int a = 0;a < Text.length();a++)
        {
            Text[a] = char((int)Text[a] + EncryptionKey);
        }
        return Text;
    }

    static string DecryptText(string Text, short EncryptionKey)
    {
        for (int a = 0;a < Text.length();a++)
        {
            Text[a] = char((int)Text[a] - EncryptionKey);
        }
        return Text;
    }

    static void SetColor(int Color)
    {
        SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), Color);
    }

};
