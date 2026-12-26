#include <windows.h>
#include "SND/slist.hpp"

using namespace usnd;

void FUN_00494B70(void)
{
    LPVOID pv_Message;

    FormatMessage(FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS, NULL, GetLastError(),
                  MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT), (LPTSTR)&pv_Message, 0, NULL);
    LocalFree(pv_Message);
}

class CUnknown0062748C
{
public:
    static slist_class<CUnknown0062748C *> ms_oUnknown0062748C;
};

slist_class<CUnknown0062748C *> CUnknown0062748C::ms_oUnknown0062748C;
