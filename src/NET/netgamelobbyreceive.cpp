#include "NET/netgamelobby.hpp"
#include <iostream>
#include <string.h>

bool CUnknown00567BE0::FUN_00567D80(void)
{
    unsigned char ucWay;
    unsigned char ucType;
    unsigned char ucReason;
    char          szText[1025];
    clGSMessage  *po_Message;

    if (m_poConnect == NULL)
        return false;
    if (!m_poConnect->FUN_0056CD00())
    {
        m_pfnUnknown34();
        return false;
    }
    while ((po_Message = (clGSMessage *)m_poConnect->FUN_0056D110(&ucWay)) != NULL)
    {
        if (m_poLog)
            m_poLog->FUN_0056EEA0(5, "ARENA", "ARENA", "RCV", po_Message);
        switch (po_Message->m_ucType)
        {
        case 0x27:
        {
            clDataList oList;

            ucReason = po_Message->m_ucType;
            po_Message->m_poData->FUN_00558740(&ucType, sizeof(ucType), 0);
            po_Message->m_poData->FUN_00558140(&oList, 1);
            oList.FUN_005582D0(szText, 0, sizeof(szText));
            break;
        }
        case 0x26:
            ucReason = po_Message->m_ucType;
            po_Message->m_poData->FUN_00558740(&ucType, sizeof(ucType), 0);
            strcpy(szText, "");
            break;
        default:
            ucType = po_Message->m_ucType;
            ucReason = 0;
            break;
        }
        switch (ucType)
        {
        case 3:
        case 15:
            FUN_00568090(po_Message->m_poData);
            break;
        case 0x30:
            FUN_005680E0(po_Message->m_poData);
            break;
        case 2:
            FUN_00568070(ucReason, szText);
            break;
        default:
            po_Message->fv_vUnknown2(_STL::cout);
            break;
        }
        delete po_Message;
    }
    return true;
}
