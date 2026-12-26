#include <windows.h>

void FUN_00494B70(void)
{
    LPVOID pv_Message;

    FormatMessage(FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS, NULL, GetLastError(),
                  MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT), (LPTSTR)&pv_Message, 0, NULL);
    LocalFree(pv_Message);
}
