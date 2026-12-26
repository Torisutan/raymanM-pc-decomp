#include "NET/netgamesocket.hpp"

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

inline clDataList *fn_po_UnknownInlinedData(clGSMessage *po_Message) { return po_Message->m_poData; }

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
            fn_po_UnknownInlinedData(this)->fv_vPrintShort(r_oStream);
            r_oStream << "\n";
        }
    }
}
