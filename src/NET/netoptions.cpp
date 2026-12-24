#include "NET/netsession.hpp"
#include <string.h>

static tdstUnknown0049B360 DAT_00627694(255);
CUnknown006275C0 DAT_006275C0;
CUnknown006275C0 *DAT_00627698 = NULL;

CUnknown006275C0 *FUN_0049CFD0(void)
{
    return DAT_00627698;
}

CUnknown006275C0::CUnknown006275C0(void)
{
    DAT_00627698 = this;
    FUN_0049D110();
}

CUnknown006275C0::~CUnknown006275C0()
{
    FUN_0049D160(m_iMode);
    DAT_00627698 = NULL;
}

int CUnknown006275C0::FUN_0049D020(void)
{
    return m_iUnknownAC;
}

void CUnknown006275C0::FUN_0049D030(const char *szText)
{
    strcpy(m_szUnknown5, szText);
}

char *CUnknown006275C0::FUN_0049D050(void)
{
    return m_szUnknown5;
}

int CUnknown006275C0::FUN_0049D060(void)
{
    return m_iUnknown28;
}

void CUnknown006275C0::FUN_0049D070(char cValue)
{
    m_cUnknown4 = cValue;
}

char CUnknown006275C0::FUN_0049D080(void)
{
    return m_cUnknown4;
}

char *CUnknown006275C0::FUN_0049D090(void)
{
    return m_szUnknown2C;
}

void CUnknown006275C0::FUN_0049D0A0(const char *szText)
{
    strcpy(m_szUnknown2C, szText);
}

void CUnknown006275C0::FUN_0049D0C0(char cValue)
{
    m_cUnknownB0 = cValue;
}

int CUnknown006275C0::FUN_0049D0D0(void)
{
    return m_iMode;
}

void CUnknown006275C0::FUN_0049D0E0(int iMode)
{
    if (iMode != m_iMode)
    {
        FUN_0049D160(m_iMode);
        FUN_0049D180(iMode);
        m_iMode = iMode;
    }
}

void CUnknown006275C0::FUN_0049D110(void)
{
    m_iMode = 0;
    m_cUnknown4 = 0;
    strcpy(m_szUnknown5, "");
    m_iUnknown28 = 0;
    strcpy(m_szUnknown2C, "");
    m_iUnknownAC = 0;
    m_cUnknownB0 = 0;
    m_cUnknownB1 = 0;
}

void CUnknown006275C0::FUN_0049D160(int iMode)
{
    switch (iMode)
    {
    case 1:
        FUN_004A3EB0();
        break;
    case 2:
        FUN_004A3EB0();
        break;
    case 3:
        FUN_004A3EB0();
        break;
    }
    FUN_0049D110();
}

void CUnknown006275C0::FUN_0049D180(int iMode)
{
    switch (iMode)
    {
    case 1:
        FUN_004A3E60(m_szUnknownB2);
        break;
    case 2:
        FUN_004A3E60(m_szUnknownB2);
        break;
    case 3:
        FUN_004A3E60(m_szUnknownB2);
        if (DAT_006276AC)
            delete DAT_006276AC;
        new CUnknown0049F290;
        break;
    }
}

void CUnknown006275C0::FUN_0049DAC0(void)
{
    if (DAT_0062757C)
    {
        if (DAT_0062757C->m_iUnknown4 != 0)
            DAT_0062757C->fv_vUnknown30();
        if (DAT_0062757C)
            delete DAT_0062757C;
        DAT_0062757C = NULL;
        if (DAT_006276AC)
            DAT_006276AC->fv_vUnknown14();
        switch (m_iMode)
        {
        case 1:
            FUN_004AE720();
            break;
        }
    }
}
