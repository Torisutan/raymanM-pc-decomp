#include <string>
#include "NET/netgamesocket.hpp"
#include <math.h>
#include <iostream>

void FUN_0056FD60(struct timeval *p_stTime)
{
    int iTime = FUN_0056C850();

    p_stTime->tv_sec = iTime / 1000;
    p_stTime->tv_usec = iTime % 1000 * 1000;
}

int FUN_0056FD90(void)
{
    return FUN_0056C850();
}

unsigned char FUN_0056FDB0(const char *p_cHead)
{
    return (unsigned char)p_cHead[3] >> 6;
}

unsigned char FUN_0056FDC0(const char *p_cHead)
{
    return p_cHead[3] & 0x3F;
}

unsigned char FUN_0056FDD0(const char *p_cHead)
{
    return p_cHead[4];
}

unsigned char FUN_0056FDE0(const char *p_cHead)
{
    return (unsigned char)p_cHead[5] >> 4;
}

unsigned char FUN_0056FDF0(const char *p_cHead)
{
    return p_cHead[5] & 0xF;
}

short FUN_0056FE00(const char *p_cHead)
{
    return *(short *)&p_cHead[5];
}

void FUN_0056FE10(char *p_cData, int iSize)
{
    int i;

    for (i = 0; i < iSize; i++)
        p_cData[i] ^= (char)(i - 0x77);
}

void FUN_0056FE40(char *p_cData, int iSize)
{
    double dSide;
    int    iSide;
    int    iLine;
    int    iColumn;
    int    i;
    int    iNb;
    short *p_wSquare;

    FUN_0056FE10(p_cData, iSize);
    dSide = sqrt(iSize);
    iSide = (int)dSide;
    if (iSide < dSide)
        iSide++;
    iNb = iSide * iSide;
    p_wSquare = (short *)FUN_0049CB30(iNb * sizeof(short));
    memset(p_wSquare, -1, iNb * sizeof(short));
    iLine = 0;
    iColumn = 0;
    for (i = 0; i < iSize; i++)
    {
        if (iColumn >= iSide)
        {
            iColumn = iLine + 2;
            iLine = iSide - 1;
        }
        else if (iLine < 0)
        {
            iLine = iColumn;
            iColumn = 0;
        }
        p_wSquare[iLine * iSide + iColumn] = (unsigned char)p_cData[i];
        iLine--;
        iColumn++;
    }
    i = 0;
    for (iLine = 0; iLine < iSide; iLine++)
    {
        for (iColumn = 0; iColumn < iSide; iColumn++)
        {
            if (p_wSquare[iLine * iSide + iColumn] != -1)
                p_cData[i++] = (char)p_wSquare[iLine * iSide + iColumn];
        }
    }
    FUN_0049CB70(p_wSquare);
}

void FUN_0056FF30(char *p_cData, int iSize)
{
    double dSide;
    int    iSide;
    int    iLine;
    int    iColumn;
    int    i;
    char  *p_cSquare;

    dSide = sqrt(iSize);
    iSide = (int)dSide;
    if (iSide < dSide)
        iSide++;
    p_cSquare = (char *)FUN_0049CB30(iSide * iSide);
    memset(p_cSquare, 0, iSide * iSide);
    iLine = 0;
    iColumn = 0;
    for (i = 0; i < iSize; i++)
    {
        if (iColumn >= iSide)
        {
            iColumn = iLine + 2;
            iLine = iSide - 1;
        }
        else if (iLine < 0)
        {
            iLine = iColumn;
            iColumn = 0;
        }
        p_cSquare[iLine * iSide + iColumn] = 1;
        iLine--;
        iColumn++;
    }
    iLine = 0;
    iColumn = 0;
    i = 0;
    while (i < iSize)
    {
        if (iColumn >= iSide)
        {
            iLine++;
            iColumn = 0;
        }
        if (p_cSquare[iLine * iSide + iColumn])
            p_cSquare[iLine * iSide + iColumn] = p_cData[i++];
        iColumn++;
    }
    iLine = 0;
    iColumn = 0;
    for (i = 0; i < iSize; i++)
    {
        if (iColumn >= iSide)
        {
            iColumn = iLine + 2;
            iLine = iSide - 1;
        }
        else if (iLine < 0)
        {
            iLine = iColumn;
            iColumn = 0;
        }
        p_cData[i] = p_cSquare[iLine * iSide + iColumn];
        iLine--;
        iColumn++;
    }
    FUN_0056FE10(p_cData, iSize);
    FUN_0049CB70(p_cSquare);
}

void FUN_00570030(char *p_cHead, int iSize)
{
    iSize = htonl(iSize);
    memcpy(p_cHead, (char *)&iSize + 1, 3);
}

void FUN_00570060(char *p_cHead, unsigned char ucKind)
{
    p_cHead[3] = (p_cHead[3] & 0x1F) | (ucKind << 6);
}

void FUN_00570080(char *p_cHead, unsigned char ucUnknown)
{
    p_cHead[3] |= ucUnknown & 0x20;
}

void FUN_005700A0(char *p_cHead, unsigned char ucType)
{
    p_cHead[4] = ucType;
}

void FUN_005700B0(char *p_cHead, unsigned char ucUnknown)
{
    p_cHead[5] = (p_cHead[5] & 0xF) | (ucUnknown << 4);
}

void FUN_005700D0(char *p_cHead, unsigned char ucUnknown)
{
    p_cHead[5] &= 0xF0;
    p_cHead[5] |= ucUnknown & 0xF;
}

void FUN_005700F0(char *p_cHead, short wSender)
{
    *(short *)&p_cHead[5] = wSender;
}

bool FUN_00570100(const char *p_cHead, int iSize)
{
    int iMessageSize;

    if (iSize >= 3)
    {
        iMessageSize = FUN_004B0A70(p_cHead);
        if (iMessageSize > 3000000)
        {
            printf("On a lSize>MAXMESSAGESIZE\n");
            return false;
        }
        if (iMessageSize < 6)
        {
            printf("On a lSize<GSHEADERSIZE\n");
            return false;
        }
    }
    return true;
}

clGSMessage::clGSMessage(unsigned char ucType, unsigned char ucUnknownA, unsigned char ucUnknownC, unsigned char ucUnknownD, const clDataList *po_Data)
{
    m_ucUnknown8 = 0;
    m_ucType = ucType;
    m_ucUnknownA = ucUnknownA;
    m_ucUnknownC = ucUnknownC;
    m_ucUnknownD = ucUnknownD;
    if (po_Data)
        m_poData = new clDataList(po_Data);
    else
        m_poData = new clDataList;
}

clGSMessage::~clGSMessage()
{
    delete m_poData;
}

char *clGSMessage::fv_p_cUnknown1(int *p_iSize)
{
    clDataBin       oBin;
    clDataSerialize oSerialize;
    char           *p_cMessage;
    int             iSize;

    oSerialize.FUN_00559020(m_poData, &oBin);
    iSize = oBin.size() + 6;
    *p_iSize = iSize;
    p_cMessage = (char *)FUN_0049CB30(iSize);
    memset(p_cMessage, 0, 6);
    FUN_00570030(p_cMessage, iSize);
    FUN_00570060(p_cMessage, 0);
    FUN_00570080(p_cMessage, m_ucUnknownA);
    FUN_005700A0(p_cMessage, m_ucType);
    FUN_005700B0(p_cMessage, m_ucUnknownC);
    FUN_005700D0(p_cMessage, m_ucUnknownD);
    _STL::copy(oBin.begin(), oBin.end(), p_cMessage + 6);
    FUN_0056FE40(p_cMessage + 6, iSize - 6);
    return p_cMessage;
}

clGSMessage *FUN_00570440(char *p_cData)
{
    clDataBin       oBin;
    clDataSerialize oSerialize;
    clDataList      oList;
    int             iSize;
    unsigned char   ucUnknownA;
    unsigned char   ucType;
    unsigned char   ucUnknownC;
    unsigned char   ucUnknownD;

    iSize = FUN_004B0A70(p_cData);
    ucUnknownA = FUN_0056FDC0(p_cData);
    ucType = FUN_0056FDD0(p_cData);
    ucUnknownC = FUN_0056FDE0(p_cData);
    ucUnknownD = FUN_0056FDF0(p_cData);
    p_cData += 6;
    FUN_0056FF30(p_cData, iSize - 6);
    iSize -= 3;
    oBin.fv_vSet(p_cData, iSize - 3);
    if (!oSerialize.FUN_00558A10(&oBin, &oList))
        return NULL;
    return new clGSMessage(ucType, ucUnknownA, ucUnknownC, ucUnknownD, &oList);
}

void clGSMessage::FUN_00570680(unsigned short uwType, char *szName)
{
    switch (uwType)
    {
        case 102:
            strcpy(szName, "LB_CONNECTIONREQUEST");
            break;
        case 38:
            strcpy(szName, "GSSUCCESS");
            break;
        case 39:
            strcpy(szName, "GSFAIL");
            break;
        case 105:
            strcpy(szName, "LB_NEWWAITMODULE");
            break;
        case 21:
            strcpy(szName, "LB_LOBBYLOGIN");
            break;
        case 19:
            strcpy(szName, "LB_LOBBYSRVREMOVED");
            break;
        case 54:
            strcpy(szName, "LB_GROUPNEW");
            break;
        case 20:
            strcpy(szName, "LB_LOBBYSRVNEW");
            break;
        case 24:
            strcpy(szName, "LB_ROOMJOIN");
            break;
        case 23:
            strcpy(szName, "LB_LOBBYJOIN");
            break;
        case 8:
            strcpy(szName, "LB_GROUPLEAVE");
            break;
        case 52:
            strcpy(szName, "LB_GROUPREMOVED");
            break;
        case 3:
            strcpy(szName, "LB_LOBBYSERVERJOIN");
            break;
        case 101:
            strcpy(szName, "LB_URGENTMESSAGE");
            break;
        case 103:
            strcpy(szName, "LB_MEMBERNEW");
            break;
        case 104:
            strcpy(szName, "LB_MEMBERREMOVE");
            break;
        case 50:
            strcpy(szName, "LB_MEMBERGROUPJOIN");
            break;
        case 51:
            strcpy(szName, "LB_MEMBERGROUPLEAVE");
            break;
        case 55:
            strcpy(szName, "LB_GROUPREMOVE");
            break;
        case 12:
            strcpy(szName, "LB_ROOMCREATE");
            break;
        case 11:
            strcpy(szName, "LB_LOBBYCREATE");
            break;
        case 56:
            strcpy(szName, "LB_GAMEDATA");
            break;
        case 13:
            strcpy(szName, "LB_SETGAMEDATA");
            break;
        case 15:
            strcpy(szName, "LB_MATCHBEGIN");
            break;
        case 16:
            strcpy(szName, "LB_MATCHFINISHED");
            break;
        case 17:
            strcpy(szName, "LB_MATCHSTART");
            break;
        case 57:
            strcpy(szName, "LB_GROUPCONFIGUPDATE");
            break;
        case 7:
            strcpy(szName, "LB_SETGROUPDATA");
            break;
        case 58:
            strcpy(szName, "LB_GROUPDATA");
            break;
        case 53:
            strcpy(szName, "LB_GROUPINFO");
            break;
        default:
            sprintf(szName, "%d", uwType);
            break;
    }
}

void clGSMessage::FUN_00570A70(unsigned char ucType, char *szName)
{
    switch (ucType)
    {
        case 58:
            strcpy(szName, "STILLALIVE");
            break;
        case 55:
            strcpy(szName, "KILLMODULE");
            break;
        case 38:
            strcpy(szName, "GSSUCCESS");
            break;
        case 39:
            strcpy(szName, "GSFAIL");
            break;
        case 1:
            strcpy(szName, "NEWUSERREQUEST");
            break;
        case 2:
            strcpy(szName, "CONNECTIONREQUEST");
            break;
        case 3:
            strcpy(szName, "PLAYERNEW");
            break;
        case 4:
            strcpy(szName, "DISCONNECTION");
            break;
        case 5:
            strcpy(szName, "PLAYERREMOVED");
            break;
        case 7:
            strcpy(szName, "NEWS");
            break;
        case 8:
            strcpy(szName, "SEARCHPLAYER");
            break;
        case 9:
            strcpy(szName, "REMOVEACCOUNT");
            break;
        case 11:
            strcpy(szName, "SERVERSLIST");
            break;
        case 127:
            strcpy(szName, "ROUTEURLIST");
            break;
        case 19:
            strcpy(szName, "PLAYERINFO");
            break;
        case 13:
            strcpy(szName, "SESSIONLIST");
            break;
        case 15:
            strcpy(szName, "PLAYERLIST");
            break;
        case 54:
            strcpy(szName, "NEWWAITMODULE");
            break;
        case 24:
            strcpy(szName, "CHAT");
            break;
        case 20:
            strcpy(szName, "CHATALL");
            break;
        case 22:
            strcpy(szName, "CHATSESSION");
            break;
        case 21:
            strcpy(szName, "CHATLIST");
            break;
        case 26:
            strcpy(szName, "CREATESESSION");
            break;
        case 27:
            strcpy(szName, "SESSIONNEW");
            break;
        case 28:
            strcpy(szName, "JOINSESSION");
            break;
        case 31:
            strcpy(szName, "JOINNEW");
            break;
        case 32:
            strcpy(szName, "LEAVESESSION");
            break;
        case 33:
            strcpy(szName, "JOINLEAVE");
            break;
        case 34:
            strcpy(szName, "SESSIONREMOVE");
            break;
        case 59:
            strcpy(szName, "PING");
            break;
        case 45:
            strcpy(szName, "UPDATEPLAYERINFO");
            break;
        case 16:
            strcpy(szName, "GETGROUPINFO");
            break;
        case 17:
            strcpy(szName, "GROUPINFO");
            break;
        case 18:
            strcpy(szName, "GETPLAYERINFO");
            break;
        case 97:
            strcpy(szName, "ADVERTISEMENT");
            break;
        case 98:
            strcpy(szName, "MODIFYUSER");
            break;
        case 99:
            strcpy(szName, "STARTGAME");
            break;
        case 40:
            strcpy(szName, "BEGINGAME");
            break;
        case 205:
            strcpy(szName, "BEGINCLIENTHOSTGAME");
            break;
        case 100:
            strcpy(szName, "CHANGEVERSION");
            break;
        case 101:
            strcpy(szName, "PAGER");
            break;
        case 102:
            strcpy(szName, "LOGIN");
            break;
        case 103:
            strcpy(szName, "PHOTO");
            break;
        case 104:
            strcpy(szName, "LOGINARENA");
            break;
        case 48:
            strcpy(szName, "MASTERCHANGED");
            break;
        case 51:
            strcpy(szName, "UPDATESESSIONSTATE");
            break;
        case 148:
            strcpy(szName, "GROUPDATA");
            break;
        case 203:
            strcpy(szName, "DEFERREDGAMESTARTED");
            break;
        case 106:
            strcpy(szName, "SQLCREATE");
            break;
        case 108:
            strcpy(szName, "SQLDELETE");
            break;
        case 107:
            strcpy(szName, "SQLSELECT");
            break;
        case 109:
            strcpy(szName, "SQLSET");
            break;
        case 110:
            strcpy(szName, "SQLSTAT");
            break;
        case 111:
            strcpy(szName, "SQLQUERY");
            break;
        case 60:
            strcpy(szName, "PLAYERKICK");
            break;
        case 61:
            strcpy(szName, "PLAYERMUTE");
            break;
        case 62:
            strcpy(szName, "ALLOWGAME");
            break;
        case 63:
            strcpy(szName, "FORBIDGAME");
            break;
        case 64:
            strcpy(szName, "GAMELIST");
            break;
        case 65:
            strcpy(szName, "UPDATEADVERTISMEMENTS");
            break;
        case 66:
            strcpy(szName, "UPDATENEWS");
            break;
        case 67:
            strcpy(szName, "VERSIONLIST");
            break;
        case 70:
            strcpy(szName, "UPDATEDISTANTROUTERS");
            break;
        case 68:
            strcpy(szName, "UPDATEVERSIONS");
            break;
        case 72:
            strcpy(szName, "STAT_PLAYER");
            break;
        case 73:
            strcpy(szName, "STAT_GAME");
            break;
        case 52:
            strcpy(szName, "URGENTMESSAGE");
            break;
        case 74:
            strcpy(szName, "UPDATEFRIEND");
            break;
        case 75:
            strcpy(szName, "ADDFRIEND");
            break;
        case 76:
            strcpy(szName, "DELFRIEND");
            break;
        case 77:
            strcpy(szName, "LOGINWAITMODULE");
            break;
        case 78:
            strcpy(szName, "LOGINFRIENDS");
            break;
        case 79:
            strcpy(szName, "ADDIGNOREFRIEND");
            break;
        case 80:
            strcpy(szName, "DELIGNOREFRIEND");
            break;
        case 81:
            strcpy(szName, "STATUSCHANGE");
            break;
        case 82:
            strcpy(szName, "JOINARENA");
            break;
        case 83:
            strcpy(szName, "LEAVEARENA");
            break;
        case 84:
            strcpy(szName, "IGNORELIST");
            break;
        case 85:
            strcpy(szName, "IGNOREFRIEND");
            break;
        case 86:
            strcpy(szName, "GETARENA");
            break;
        case 87:
            strcpy(szName, "GETSESSION");
            break;
        case 88:
            strcpy(szName, "PAGEPLAYER");
            break;
        case 89:
            strcpy(szName, "FRIENDLIST");
            break;
        case 90:
            strcpy(szName, "PEERMSG");
            break;
        case 91:
            strcpy(szName, "PEERPLAYER");
            break;
        case 92:
            strcpy(szName, "DISCONNECTFRIENDS");
            break;
        case 93:
            strcpy(szName, "JOINWAITMODULE");
            break;
        case 94:
            strcpy(szName, "LOGINSESSION");
            break;
        case 95:
            strcpy(szName, "DISCONNECTSESSION");
            break;
        case 133:
            strcpy(szName, "CHANGEFRIEND");
            break;
        case 141:
            strcpy(szName, "ARENANEW");
            break;
        case 143:
            strcpy(szName, "NEWBASICGROUP");
            break;
        case 144:
            strcpy(szName, "ARENAREMOVED");
            break;
        case 145:
            strcpy(szName, "DELETEBASICGROUP");
            break;
        case 131:
            strcpy(szName, "DISTANCEVECTOR");
            break;
        case 132:
            strcpy(szName, "WRAPPEDMESSAGE");
            break;
        case 96:
            strcpy(szName, "PLAYERDISCONNECT");
            break;
        case 134:
            strcpy(szName, "NEWRELFRIEND");
            break;
        case 135:
            strcpy(szName, "DELRELFRIEND");
            break;
        case 136:
            strcpy(szName, "NEWIGNOREFRIEND");
            break;
        case 137:
            strcpy(szName, "DELETEIGNOREFRIEND");
            break;
        case 138:
            strcpy(szName, "ARENACONNECTION");
            break;
        case 139:
            strcpy(szName, "ARENADISCONNECTION");
            break;
        case 140:
            strcpy(szName, "ARENAWAITMODULE");
            break;
        case 146:
            strcpy(szName, "SESSIONSBEGIN");
            break;
        case 158:
            strcpy(szName, "ROUTERPLAYERNEW");
            break;
        case 151:
            strcpy(szName, "ARENA_MESSAGE");
            break;
        case 166:
            strcpy(szName, "UPDATEPLAYERPING");
            break;
        case 157:
            strcpy(szName, "ARENALISTREQUEST");
            break;
        case 159:
            strcpy(szName, "BASEGROUPREQUEST");
            break;
        case 179:
            strcpy(szName, "SLEEP");
            break;
        case 180:
            strcpy(szName, "WAKEUP");
            break;
        case 181:
            strcpy(szName, "SYSTEMPAGE");
            break;
        case 189:
            strcpy(szName, "SESSIONOPEN");
            break;
        case 190:
            strcpy(szName, "SESSIONCLOSE");
            break;
        case 169:
            strcpy(szName, "UPDATEGROUPSIZE");
            break;
        case 202:
            strcpy(szName, "UPDATEGROUPPING");
            break;
        case 71:
            strcpy(szName, "ADMINLOGIN");
            break;
        case 199:
            strcpy(szName, "GETPERSISTANTGROUPINFO");
            break;
        case 212:
            strcpy(szName, "GROUPSZDATA");
            break;
        case 211:
            strcpy(szName, "SETGROUPSZDATA");
            break;
        case 192:
            strcpy(szName, "LOGINCLANMANAGER");
            break;
        case 193:
            strcpy(szName, "DISCONNECTCLANMANAGER");
            break;
        case 194:
            strcpy(szName, "CLANMANAGERPAGE");
            break;
        case 195:
            strcpy(szName, "UPDATECLANPLAYER");
            break;
        case 196:
            strcpy(szName, "PLAYERCLANS");
            break;
        case 209:
            strcpy(szName, "LOBBY_MSG");
            break;
        case 210:
            strcpy(szName, "LOBBYSERVERLOGIN");
            break;
        default:
            sprintf(szName, "%d", ucType);
            break;
    }
}

void clGSMessage::fv_vUnknown3(void)
{
    char a128_cName[128];

    FUN_00570A70(m_ucType, a128_cName);
    printf("[%s] ", a128_cName);
    if (m_ucType == 38 || m_ucType == 39)
    {
        clDataList    oList;
        unsigned char ucType;
        short         wType;

        if (!m_poData->FUN_00558740(&ucType, 1, 0))
        {
            m_poData->FUN_00558520(&wType, 0);
            ucType = (unsigned char)wType;
        }
        FUN_00570A70(ucType, a128_cName);
        printf("[%s", a128_cName);
        if (m_poData->FUN_00558140(&oList, 1))
            oList.fv_vPrint();
        printf("]\n");
    }
    else
    {
        if (m_ucType == 209)
        {
            bool       bLobby = false;
            clDataList oList;
            char       a16_cLobby[16];
            short      wType;

            m_poData->FUN_00558520(&wType, 0);
            if (wType == 0)
            {
                clDataList oLobby;

                m_poData->FUN_005582D0(a16_cLobby, 0, sizeof(a16_cLobby));
                m_poData->FUN_00558140(&oLobby, 1);
                oLobby.FUN_00558520(&wType, 0);
                oLobby.FUN_00558140(&oList, 1);
                printf("[\"%s\" ", a16_cLobby);
                bLobby = true;
            }
            else
                m_poData->FUN_00558140(&oList, 1);
            FUN_00570680(wType, a128_cName);
            printf("[%s", a128_cName);
            if (wType != 38 && wType != 39)
                oList.fv_vPrint();
            else
            {
                clDataList oSub;
                short      wSubType;

                oList.FUN_00558520(&wSubType, 0);
                FUN_00570680(wSubType, a128_cName);
                printf("[%s", a128_cName);
                if (oList.FUN_00558140(&oSub, 1))
                    oSub.fv_vPrint();
            }
            if (bLobby)
                printf("] ");
            printf("]\n");
        }
        else
        {
            m_poData->fv_vPrint();
            printf("\n");
        }
    }
}

void clGSMessage::fv_vUnknown2(_STL::ostream &r_oStream)
{
    char a128_cName[128];

    FUN_00570A70(m_ucType, a128_cName);
    r_oStream << "[";
    r_oStream << a128_cName;
    r_oStream << "] ";
    if (m_ucType == 38 || m_ucType == 39)
    {
        clDataList    oList;
        unsigned char ucType;
        short         wType;

        if (!m_poData->FUN_00558740(&ucType, 1, 0))
        {
            m_poData->FUN_00558520(&wType, 0);
            ucType = (unsigned char)wType;
        }
        FUN_00570A70(ucType, a128_cName);
        r_oStream << "[ ";
        r_oStream << a128_cName;
        r_oStream << " ";
        if (m_poData->FUN_00558140(&oList, 1))
            oList.fv_vPrintShort(r_oStream);
        r_oStream << "]\n";
    }
    else
    {
        if (m_ucType == 209)
        {
            bool       bLobby = false;
            clDataList oList;
            short      wType;

            m_poData->FUN_00558520(&wType, 0);
            if (wType == 0)
            {
                clDataList oLobby;
                char       a16_cLobby[16];

                m_poData->FUN_005582D0(a16_cLobby, 0, sizeof(a16_cLobby));
                m_poData->FUN_00558140(&oLobby, 1);
                oLobby.FUN_00558520(&wType, 0);
                oLobby.FUN_00558140(&oList, 1);
                r_oStream << "[\"";
                r_oStream << a16_cLobby;
                r_oStream << "\" ";
                bLobby = true;
            }
            else
                m_poData->FUN_00558140(&oList, 1);
            FUN_00570680(wType, a128_cName);
            r_oStream << "[ ";
            r_oStream << a128_cName;
            r_oStream << " ";
            if (wType != 38 && wType != 39)
                oList.fv_vPrintShort(r_oStream);
            else
            {
                clDataList oSub;
                short      wSubType;

                oList.FUN_00558520(&wSubType, 0);
                FUN_00570680(wSubType, a128_cName);
                r_oStream << "[ ";
                r_oStream << a128_cName;
                r_oStream << " ";
                if (oList.FUN_00558140(&oSub, 1))
                    oSub.fv_vPrintShort(r_oStream);
            }
            if (bLobby)
                r_oStream << "] ";
            r_oStream << "]\n";
        }
        else
        {
            fn_po_UnknownInlinedData()->fv_vPrintShort(r_oStream);
            r_oStream << "\n";
        }
    }
}

clGameMessage::clGameMessage(short wSender, unsigned char ucType, unsigned char ucUnknownA, const char *p_cData, int iSize)
{
    m_ucUnknown8 = 1;
    m_ucType = ucType;
    m_ucUnknownA = ucUnknownA;
    m_wSender = wSender;
    m_p_ucData = (unsigned char *)FUN_0049CB30(iSize);
    memcpy(m_p_ucData, p_cData, iSize);
    m_iSize = iSize;
}

clGameMessage::clGameMessage(const clGameMessage &r_oMessage)
{
    m_ucUnknown8 = 1;
    m_ucType = r_oMessage.m_ucType;
    m_ucUnknownA = r_oMessage.m_ucUnknownA;
    m_wSender = r_oMessage.m_wSender;
    m_iSize = r_oMessage.m_iSize;
    m_p_ucData = (unsigned char *)FUN_0049CB30(m_iSize);
    memcpy(m_p_ucData, r_oMessage.m_p_ucData, m_iSize);
}

clGameMessage::~clGameMessage()
{
    if (m_p_ucData)
        FUN_0049CB70(m_p_ucData);
}

char *clGameMessage::fv_p_cUnknown1(int *p_iSize)
{
    char *p_cMessage;
    int   iSize;

    iSize = m_iSize + 7;
    *p_iSize = iSize;
    p_cMessage = (char *)FUN_0049CB30(iSize);
    memset(p_cMessage, 0, 7);
    FUN_00570030(p_cMessage, iSize);
    FUN_00570060(p_cMessage, 1);
    FUN_00570080(p_cMessage, m_ucUnknownA);
    FUN_005700A0(p_cMessage, m_ucType);
    FUN_005700F0(p_cMessage, m_wSender);
    memcpy(p_cMessage + 7, m_p_ucData, m_iSize);
    FUN_0056FE40(p_cMessage + 7, m_iSize);
    return p_cMessage;
}

clGameMessage *FUN_00572360(char *p_cData)
{
    int           iSize;
    unsigned char ucUnknownA;
    unsigned char ucType;
    short         wSender;

    iSize = FUN_004B0A70(p_cData);
    ucUnknownA = FUN_0056FDC0(p_cData);
    ucType = FUN_0056FDD0(p_cData);
    wSender = FUN_0056FE00(p_cData);
    p_cData += 7;
    FUN_0056FF30(p_cData, iSize - 7);
    return new clGameMessage(wSender, ucType, ucUnknownA, p_cData, iSize - 7);
}

void clGameMessage::FUN_005723D0(unsigned char ucType, char *szName)
{
    switch (ucType)
    {
        case 5:
            sprintf(szName, "SENDTOALLPLAYERS");
            break;
        case 1:
            sprintf(szName, "SENDTOOTHERPLAYERS");
            break;
        case 2:
            sprintf(szName, "SENDTOPLAYERGROUP");
            break;
        case 3:
            sprintf(szName, "SENDTOPLAYER");
            break;
        case 4:
            sprintf(szName, "SENDTOSERVER");
            break;
        default:
            sprintf(szName, "%d", ucType);
            break;
    }
}

void clGameMessage::FUN_00572490(char *szName)
{
    switch (m_p_ucData[0])
    {
        case 250:
            sprintf(szName, "EVENT_REGISTER");
            break;
        case 249:
            sprintf(szName, "EVENT_OWNID");
            break;
        case 243:
            sprintf(szName, "EVENT_NEWPLAYER");
            break;
        case 242:
            sprintf(szName, "EVENT_PLAYERLEFT");
            break;
        case 241:
            sprintf(szName, "EVENT_NEWMASTER");
            break;
        case 240:
            sprintf(szName, "EVENT_SERVERTIME");
            break;
        case 239:
            sprintf(szName, "EVENT_PLAYERINFOS");
            break;
        default:
            sprintf(szName, "%d", m_p_ucData[0]);
            break;
    }
}

void clGameMessage::fv_vUnknown3(void)
{
    char a128_cName[128];
    int  i;

    FUN_005723D0(m_ucType, a128_cName);
    printf("%s:", a128_cName);
    FUN_00572490(a128_cName);
    printf("%s:   ", a128_cName);
    printf("  Sender=%d", m_wSender);
    printf("  Message=");
    for (i = 0; i < m_iSize; i++)
        printf("%d-", m_p_ucData[i]);
    printf("\n");
}

void clGameMessage::fv_vUnknown2(_STL::ostream &r_oStream)
{
    char a128_cName[128];
    int  i;

    FUN_005723D0(m_ucType, a128_cName);
    r_oStream << a128_cName;
    r_oStream << ":";
    FUN_00572490(a128_cName);
    r_oStream << a128_cName;
    r_oStream << ":   ";
    r_oStream << "  Sender=";
    r_oStream << m_wSender;
    r_oStream << "  Message=";
    for (i = 0; i < m_iSize; i++)
        r_oStream << (int)m_p_ucData[i] << "-";
    r_oStream << "\n";
}
