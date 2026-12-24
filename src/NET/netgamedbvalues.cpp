#include "NET/netgamedb.hpp"

CUnknown00560D60::CUnknown00560D60(const char *szSetProc, const char *szGetProc)
{
    m_poSet = new clFieldList(szSetProc, szGetProc);
    m_poGet = new clFieldList(szSetProc, szGetProc);
}

CUnknown00560D60::~CUnknown00560D60()
{
    delete m_poSet;
    delete m_poGet;
}

void CUnknown00560D60::FUN_00560E30(const char *szName, int iType, const char *szValue, int iSize)
{
    m_poSet->FUN_00564560(szName, iType, szValue, iSize);
    m_poGet->FUN_00564560(szName, iType, szValue, iSize);
}

clAsyncDBQuery *CUnknown00560D60::FUN_00560E70(clBaseList *po_Bases, int iPlayer, const char *szPlayer, const char *p_cData)
{
    m_poSet->FUN_00564950(p_cData);
    return new CUnknown00563BA0(szPlayer, m_poSet);
}

clAsyncDBQuery *CUnknown00560D60::FUN_00560EF0(clBaseList *po_Bases, int iPlayer, const char *szPlayer)
{
    return new CUnknown00563D40(iPlayer, szPlayer, m_poGet);
}
