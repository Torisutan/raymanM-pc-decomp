#include "NET/netgamelan.hpp"
#include <winsock2.h>
#include <ws2tcpip.h>
#include <string.h>

bool FUN_005542A0(unsigned long *p_ulAddress, unsigned long *p_ulMask)
{
    SOCKET          hSocket;
    INTERFACE_INFO *a_stInterfaces;
    int             iNb;
    int             iResult;
    int             iError;
    unsigned long   ulSize;
    bool            bFound;

    hSocket = socket(AF_INET, SOCK_DGRAM, 0);
    if (hSocket == INVALID_SOCKET)
        return false;
    iNb = 2;
    a_stInterfaces = NULL;
    do
    {
        if (a_stInterfaces != NULL)
            delete [] a_stInterfaces;
        iNb *= 2;
        a_stInterfaces = new INTERFACE_INFO[iNb];
        iResult = WSAIoctl(hSocket, SIO_GET_INTERFACE_LIST, NULL, 0, a_stInterfaces, iNb * sizeof(INTERFACE_INFO), &ulSize, NULL, NULL);
        iError = WSAGetLastError();
    } while (iError == WSAENOBUFS);
    if (iError == 0 && iResult == 0)
    {
        *p_ulAddress = a_stInterfaces[0].iiAddress.AddressIn.sin_addr.s_addr;
        if (*p_ulAddress == 0x0100007F)
        {
            *p_ulAddress = a_stInterfaces[1].iiAddress.AddressIn.sin_addr.s_addr;
            *p_ulMask = a_stInterfaces[1].iiNetmask.AddressIn.sin_addr.s_addr;
        }
        else
            *p_ulMask = a_stInterfaces[0].iiNetmask.AddressIn.sin_addr.s_addr;
        bFound = true;
    }
    else
        bFound = false;
    if (a_stInterfaces != NULL)
        delete [] a_stInterfaces;
    closesocket(hSocket);
    return bFound;
}

bool FUN_00554380(char *p_cAddress, char *p_cMask)
{
    unsigned long ulAddress;
    unsigned long ulMask;

    if (FUN_005542A0(&ulAddress, &ulMask))
    {
        strncpy(p_cAddress, inet_ntoa(*(struct in_addr *)&ulAddress), 128);
        strncpy(p_cMask, inet_ntoa(*(struct in_addr *)&ulMask), 128);
        return true;
    }
    strcpy(p_cAddress, "");
    strcpy(p_cMask, "");
    return false;
}

bool FUN_00554410(unsigned long ulAddress, unsigned long ulMask, char *p_cBroadcast)
{
    char  a4_a4_cResult[4][4];
    char  a4_a4_cMask[4][4];
    char  a4_a4_cAddress[4][4];
    char  a129_cMask[129];
    char  a129_cAddress[129];
    char *p_cPart;
    int   i;

    strcpy(p_cBroadcast, "");
    ulMask = ~ulMask;
    strncpy(a129_cMask, inet_ntoa(*(struct in_addr *)&ulMask), 128);
    strncpy(a129_cAddress, inet_ntoa(*(struct in_addr *)&ulAddress), 128);
    p_cPart = strtok(a129_cMask, ".");
    strncpy(a4_a4_cMask[0], p_cPart, 4);
    i = 1;
    while (p_cPart != NULL)
    {
        strncpy(a4_a4_cMask[i++], p_cPart, 4);
        p_cPart = strtok(NULL, ".");
    }
    p_cPart = strtok(a129_cAddress, ".");
    strncpy(a4_a4_cAddress[0], p_cPart, 4);
    i = 1;
    while (p_cPart != NULL)
    {
        strncpy(a4_a4_cAddress[i++], p_cPart, 4);
        p_cPart = strtok(NULL, ".");
    }
    for (i = 1; i < 5; i++)
    {
        if (strcmp(a4_a4_cMask[i], "0") == 0)
            strncpy(a4_a4_cResult[i], a4_a4_cAddress[i], 4);
        else
            strncpy(a4_a4_cResult[i], a4_a4_cMask[i], 4);
    }
    for (i = 1; i < 4; i++)
    {
        strncat(p_cBroadcast, a4_a4_cResult[i], 4);
        strncat(p_cBroadcast, ".", 1);
    }
    strncat(p_cBroadcast, "255", 3);
    return true;
}

bool FUN_00554580(const char *szAddress, const char *szMask, char *p_cBroadcast)
{
    unsigned long ulAddress;
    unsigned long ulMask;

    ulAddress = inet_addr(szAddress);
    ulMask = inet_addr(szMask);
    if (ulAddress != INADDR_NONE && ulMask != INADDR_NONE)
        return FUN_00554410(ulAddress, ulMask, p_cBroadcast);
    FUN_005542A0(&ulAddress, &ulMask);
    FUN_00554410(ulAddress, ulMask, p_cBroadcast);
    return false;
}
