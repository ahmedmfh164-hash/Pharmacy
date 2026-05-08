
#include "clsLogin.h"


int main()
{
    while (true)
    {
        if (!clsLoginScreen::ShowLogicScreen())
            break;
    }

    system("pause>0");
}