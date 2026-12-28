#include <winsock2.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#define NET_NETGAMEDATA_CPP
#include "NET/netgame.hpp"

using _STL::ostream;
using _STL::ios;

void clDataStr::fv_vPrintLong(ostream &r_oStream, int iIndent) const
{
    tString oIndent(iIndent, ' ');

    r_oStream << oIndent;
    r_oStream << "String->{" << *this << "}\n";
}

ostream &operator<<(ostream &r_oStream, const clDataStr &r_oText)
{
    return r_oStream << r_oText.c_str();
}

void clDataBin::FUN_00556B00(const tBytes &r_oData)
{
    if (&r_oData != this)
    {
        clear();
        insert(begin(), r_oData.begin(), r_oData.end());
    }
}

void clDataBin::fv_vPrintLong(ostream &r_oStream, int iIndent) const
{
    tString        oIndent(iIndent, ' ');
    const_iterator p_cByte;

    r_oStream << oIndent << "Binary->{";
    p_cByte = begin();
    r_oStream.flags(ios::hex | ios::uppercase);
    for (; p_cByte != end(); ++p_cByte)
    {
        short wHigh = (char)((*p_cByte >> 4) & 0xF);
        short wLow = (char)(*p_cByte & 0xF);

        r_oStream << wHigh << wLow << ' ';
    }
    r_oStream.unsetf(ios::hex | ios::uppercase);
    r_oStream << "}\n";
}

void clDataBin::fv_vPrintShort(ostream &r_oStream) const
{
    long  lValue;
    short wValue;
    char  cValue;

    switch (size())
    {
    case 1:
        _STL::copy(begin(), begin() + sizeof(cValue), (char *)&cValue);
        r_oStream << " b" << (int)cValue << " ";
        break;
    case 2:
        _STL::copy(begin(), begin() + sizeof(wValue), (char *)&wValue);
        r_oStream << " b" << (int)wValue << " ";
        break;
    case 4:
        _STL::copy(begin(), begin() + sizeof(lValue), (char *)&lValue);
        r_oStream << " b" << lValue << " ";
        break;
    default:
        r_oStream << "... " << size() << " ...";
        break;
    }
}

void clDataBin::fv_vPrint(void)
{
    long  lValue;
    short wValue;
    char  cValue;

    switch (size())
    {
    case 1:
        _STL::copy(begin(), begin() + sizeof(cValue), (char *)&cValue);
        printf(" b%d ", cValue);
        break;
    case 2:
        _STL::copy(begin(), begin() + sizeof(wValue), (char *)&wValue);
        printf(" b%d ", wValue);
        break;
    case 4:
        _STL::copy(begin(), begin() + sizeof(lValue), (char *)&lValue);
        printf(" b%d ", lValue);
        break;
    default:
        printf("... %d ...", size());
        break;
    }
}

void clDataBin::fv_vSet(const char *p_cData, int iSize)
{
    clear();
    for (const char *p_cByte = p_cData, *p_cEnd = p_cData + iSize; p_cByte != p_cEnd; ++p_cByte)
        push_back(*p_cByte);
}

void clDataLong::fv_vPrintLong(ostream &r_oStream, int iIndent) const
{
    tString oIndent(iIndent, ' ');

    r_oStream << oIndent;
    r_oStream << "Long->{" << m_lValue << "}\n";
}

clDataList::clDataList(const clDataList *po_List) : clData(C_iList)
{
    clData        *po_New = NULL;
    const_iterator oIt = po_List->begin();

    while (oIt != po_List->end())
    {
        switch ((*oIt)->m_iType)
        {
        case C_iText:
            po_New = new clDataStr((clDataStr *)*oIt);
            break;
        case C_iBytes:
            po_New = new clDataBin((clDataBin *)*oIt);
            break;
        case C_iList:
            po_New = new clDataList((clDataList *)*oIt);
            break;
        case C_iLong:
            po_New = new clDataLong((clDataLong *)*oIt);
            break;
        }
        if (po_New != NULL)
            push_back(po_New);
        ++oIt;
    }
}

void clDataList::FUN_00557410(const clDataList *po_List)
{
    clData        *po_New = NULL;
    const_iterator oIt = po_List->begin();

    if (po_List != this)
    {
        clear();
        while (oIt != po_List->end())
        {
            switch ((*oIt)->m_iType)
            {
            case C_iText:
                po_New = new clDataStr((clDataStr *)*oIt);
                break;
            case C_iBytes:
                po_New = new clDataBin((clDataBin *)*oIt);
                break;
            case C_iList:
                po_New = new clDataList((clDataList *)*oIt);
                break;
            case C_iLong:
                po_New = new clDataLong((clDataLong *)*oIt);
                break;
            }
            if (po_New != NULL)
                push_back(po_New);
            ++oIt;
            po_New = NULL;
        }
    }
}

void clDataList::fv_vPrintAll(ostream &r_oStream, int iIndent) const
{
    tString        oIndent(iIndent, ' ');
    const_iterator oIt = begin();

    r_oStream << oIndent;
    r_oStream << "[\n";
    for (; oIt != end(); oIt++)
        (*oIt)->fv_vPrintAll(r_oStream, iIndent + 2);
    r_oStream << oIndent;
    r_oStream << "]\n";
}

void clDataList::fv_vPrintLong(ostream &r_oStream, int iIndent) const
{
    tString        oIndent(iIndent, ' ');
    const_iterator oIt = begin();

    r_oStream << oIndent;
    r_oStream << "[\n";
    for (; oIt != end(); oIt++)
    {
        if ((*oIt)->m_iType != C_iList)
            (*oIt)->fv_vPrintLong(r_oStream, iIndent + 2);
    }
    r_oStream << oIndent;
    r_oStream << "]\n";
}

void clDataList::fv_vPrintShort(ostream &r_oStream) const
{
    const_iterator oIt = begin();

    r_oStream << '[';
    for (; oIt != end(); ++oIt)
        (*oIt)->fv_vPrintShort(r_oStream);
    r_oStream << ']';
}

void clDataList::fv_vPrint(void)
{
    iterator oIt = begin();

    printf("[");
    for (; oIt != end(); ++oIt)
        (*oIt)->fv_vPrint();
    printf("]");
}

int clDataList::fv_iGetSize(void)
{
    int      iSize = 0;
    iterator oIt = begin();

    for (; oIt != end(); ++oIt)
        iSize += (*oIt)->fv_iGetSize();
    return iSize;
}

int clDataList::fv_iGetNbElements(void)
{
    return size();
}

void clDataList::FUN_00557C50(const char *szText)
{
    clDataStr *po_Text = new clDataStr;

    *po_Text = szText;
    push_back(po_Text);
}

void clDataList::FUN_00557DB0(const void *p_vData, int iSize)
{
    clDataBin *po_Data = new clDataBin;

    po_Data->fv_vSet((const char *)p_vData, iSize);
    push_back(po_Data);
}

void clDataList::FUN_00557E90(clDataList *po_List)
{
    clDataList *po_New = new clDataList;

    po_New->FUN_00557410(po_List);
    push_back(po_New);
}

void clDataList::FUN_00557F70(const int &r_iValue)
{
    char a32_cText[32];

    sprintf(a32_cText, "%d", r_iValue);
    FUN_00557C50(a32_cText);
}

bool clDataList::FUN_00557FB0(clDataStr *po_Text, unsigned int uiIndex)
{
    bool bError = false;

    if (uiIndex < size())
    {
        iterator oIt = begin();

        for (unsigned int uiElt = 0; uiElt < uiIndex; uiElt++)
            ++oIt;
        if ((*oIt)->m_iType == C_iText)
            po_Text->fn_vSet((clDataStr *)*oIt);
        else
            bError = true;
    }
    else
        bError = true;
    return bError ? false : true;
}

bool clDataList::FUN_005580B0(clDataBin *po_Data, unsigned int uiIndex)
{
    bool bError = false;

    if (uiIndex < size())
    {
        iterator oIt = begin();

        for (unsigned int uiElt = 0; uiElt < uiIndex; uiElt++)
            ++oIt;
        if ((*oIt)->m_iType == C_iBytes)
            po_Data->fn_vSet((clDataBin *)*oIt);
        else
            bError = true;
    }
    else
        bError = true;
    return bError ? false : true;
}

bool clDataList::FUN_00558140(clDataList *po_List, unsigned int uiIndex)
{
    bool bError = false;

    po_List->clear();
    if (fn_bUnknownInlinedHas(uiIndex) && po_List != this)
    {
        iterator oIt = begin();

        for (unsigned int uiElt = 0; uiElt < uiIndex; uiElt++)
            ++oIt;
        if ((*oIt)->m_iType == C_iList)
            po_List->FUN_00557410((clDataList *)*oIt);
        else
            bError = true;
    }
    else
        bError = true;
    return bError ? false : true;
}

bool clDataList::FUN_005581C0(char *szText, int iIndex)
{
    clDataStr oText;
    bool      bOk = FUN_00557FB0(&oText, iIndex);

    if (bOk)
        strcpy(szText, oText.c_str());
    return bOk;
}

bool clDataList::FUN_005582D0(char *szText, int iIndex, int iSize)
{
    clDataStr oText;
    bool      bOk = FUN_00557FB0(&oText, iIndex);

    if (bOk)
    {
        strncpy(szText, oText.c_str(), iSize);
        if (oText.size() >= iSize)
        {
            szText[iSize - 1] = 0;
            return false;
        }
    }
    return bOk;
}

bool clDataList::FUN_00558410(int *p_iValue, int iIndex)
{
    clDataStr oText;
    bool      bOk = FUN_00557FB0(&oText, iIndex);

    if (bOk)
        *p_iValue = atoi(oText.c_str());
    return bOk;
}

bool clDataList::FUN_00558520(short *p_wValue, int iIndex)
{
    clDataStr oText;
    bool      bOk = FUN_00557FB0(&oText, iIndex);

    if (bOk)
        *p_wValue = atoi(oText.c_str());
    return bOk;
}

bool clDataList::FUN_00558630(char *p_cValue, int iIndex)
{
    clDataStr oText;
    bool      bOk = FUN_00557FB0(&oText, iIndex);

    if (bOk)
        *p_cValue = atoi(oText.c_str());
    return bOk;
}

bool clDataList::FUN_00558740(void *p_vValue, int iSize, int iIndex)
{
    clDataBin oData;
    bool      bOk = FUN_005580B0(&oData, iIndex);

    if (bOk)
        bOk &= iSize == oData.size();
    if (bOk)
        _STL::copy(oData.begin(), oData.end(), (char *)p_vValue);
    return bOk;
}

bool clDataList::FUN_00558830(void *p_vValue, int iIndex, unsigned int uiSize)
{
    clDataBin    oData;
    bool         bOk = FUN_005580B0(&oData, iIndex);

    if (bOk)
        bOk &= oData.size() <= uiSize;

    unsigned int uiCount = min(uiSize, oData.size());

    memset(p_vValue, 0, uiSize);
    if (bOk)
        _STL::copy(oData.begin(), oData.begin() + uiCount, (char *)p_vValue);
    return bOk;
}

clData *clDataList::FUN_00558950(unsigned int uiIndex)
{
    if (uiIndex < size())
    {
        iterator oIt = begin();

        for (unsigned int uiElt = 0; uiElt < uiIndex; uiElt++)
            ++oIt;
        return *oIt;
    }
    return NULL;
}

bool clDataList::FUN_00558990(clDataStr **p_po_Text, int iIndex)
{
    bool    bError = false;
    clData *po_Data = FUN_00558950(iIndex);

    if (po_Data != NULL && po_Data->m_iType == C_iText)
        *p_po_Text = (clDataStr *)po_Data;
    else
        bError = true;
    return bError ? false : true;
}

bool clDataList::FUN_005589D0(clDataBin **p_po_Data, int iIndex)
{
    bool    bError = false;
    clData *po_Data = FUN_00558950(iIndex);

    if (po_Data != NULL && po_Data->m_iType == C_iBytes)
        *p_po_Data = (clDataBin *)po_Data;
    else
        bError = true;
    return bError ? false : true;
}

bool clDataSerialize::FUN_00558A10(const clDataBin *po_Source, clDataList *po_List)
{
    bool        bError = false;
    const char *p_cPos;
    const char *p_cEnd;

    po_List->clear();
    p_cPos = po_Source->begin();
    p_cEnd = po_Source->end();
    while (!bError && p_cPos != p_cEnd)
    {
        if (*p_cPos == m_cOpen)
        {
            ++p_cPos;
            bError = !FUN_00558AD0(po_Source, p_cPos, po_List);
        }
        else if (*p_cPos == m_cText)
        {
            ++p_cPos;
            bError = !FUN_00558C70(po_Source, p_cPos, po_List);
        }
        else if (*p_cPos == m_cLong)
        {
            ++p_cPos;
            bError = !FUN_00558E20(po_Source, p_cPos, po_List);
        }
        else if (*p_cPos == m_cBytes)
        {
            ++p_cPos;
            bError = !FUN_00558ED0(po_Source, p_cPos, po_List);
        }
        else
            bError = true;
    }
    return bError ? false : true;
}

bool clDataSerialize::FUN_00558AD0(const clDataBin *po_Source, const char *&r_p_cPos, clDataList *po_List)
{
    bool        bError = false;
    const char *p_cPos = r_p_cPos;
    const char *p_cEnd = po_Source->end();
    clDataList *po_New = new clDataList;

    while (!bError && p_cPos != p_cEnd && *p_cPos != m_cClose)
    {
        if (*p_cPos == m_cOpen)
        {
            ++p_cPos;
            bError = !FUN_00558AD0(po_Source, p_cPos, po_New);
        }
        else if (*p_cPos == m_cText)
        {
            ++p_cPos;
            bError = !FUN_00558C70(po_Source, p_cPos, po_New);
        }
        else if (*p_cPos == m_cLong)
        {
            ++p_cPos;
            bError = !FUN_00558E20(po_Source, p_cPos, po_New);
        }
        else if (*p_cPos == m_cBytes)
        {
            ++p_cPos;
            bError = !FUN_00558ED0(po_Source, p_cPos, po_New);
        }
        else
            bError = true;
    }
    if (!bError && p_cPos != p_cEnd && *p_cPos == m_cClose)
        ++p_cPos;
    else
        bError = true;
    po_List->push_back(po_New);
    r_p_cPos = p_cPos;
    return bError ? false : true;
}

bool clDataSerialize::FUN_00558C70(const clDataBin *po_Source, const char *&r_p_cPos, clDataList *po_List)
{
    tString     oText("");
    bool        bError = false;
    const char *p_cPos = r_p_cPos;
    const char *p_cEnd = po_Source->end();
    clDataStr  *po_New = new clDataStr;

    for (; p_cPos != p_cEnd && *p_cPos != 0; ++p_cPos)
        oText.push_back(*p_cPos);
    if (p_cPos != p_cEnd)
    {
        po_New->append(oText);
        ++p_cPos;
    }
    else
        bError = true;
    po_List->push_back(po_New);
    r_p_cPos = p_cPos;
    return bError ? false : true;
}

bool clDataSerialize::FUN_00558E20(const clDataBin *po_Source, const char *&r_p_cPos, clDataList *po_List)
{
    bool        bError = false;
    const char *p_cPos = r_p_cPos;
    const char *p_cEnd = po_Source->end();
    clDataLong *po_New = new clDataLong;

    if (p_cPos != p_cEnd && p_cPos + 1 != p_cEnd && p_cEnd - p_cPos >= sizeof(unsigned long))
    {
        unsigned long ulNetValue = *(const unsigned long *)p_cPos;

        p_cPos += sizeof(ulNetValue);
        po_New->fn_vSetNet(ulNetValue);
    }
    else
        bError = true;
    po_List->push_back(po_New);
    r_p_cPos = p_cPos;
    return bError ? false : true;
}

bool clDataSerialize::FUN_00558ED0(const clDataBin *po_Source, const char *&r_p_cPos, clDataList *po_List)
{
    bool        bError = false;
    const char *p_cPos = r_p_cPos;
    const char *p_cEnd = po_Source->end();
    clDataBin  *po_New = new clDataBin;

    if (p_cPos != p_cEnd && p_cPos + 1 != p_cEnd)
    {
        unsigned long ulSize;
        char         *p_cSize = (char *)&ulSize;

        p_cSize[0] = *p_cPos++;
        p_cSize[1] = *p_cPos++;
        p_cSize[2] = *p_cPos++;
        p_cSize[3] = *p_cPos++;
        ulSize = ntohl(ulSize);
        if (p_cEnd - p_cPos >= ulSize && ulSize <= 0xFFFFFFFF)
        {
            r_p_cPos = p_cPos;
            p_cPos += ulSize;
            po_New->insert(po_New->begin(), r_p_cPos, p_cPos);
        }
        else
            bError = true;
    }
    else
        bError = true;
    po_List->push_back(po_New);
    r_p_cPos = p_cPos;
    return bError ? false : true;
}

bool clDataSerialize::FUN_00559020(const clDataList *po_List, clDataBin *po_Dest)
{
    po_Dest->clear();
    return FUN_00559050(po_List, po_Dest);
}

bool clDataSerialize::FUN_00559050(const clDataList *po_List, clDataBin *po_Dest)
{
    bool bError = false;
    clDataList::const_iterator oEnd = po_List->end();
    clDataList::const_iterator oIt = po_List->begin();

    while (!bError && oIt != oEnd)
    {
        if ((*oIt)->m_iType == clData::C_iList)
        {
            po_Dest->push_back(m_cOpen);
            bError = !FUN_00559050((const clDataList *)(*oIt), po_Dest);
            po_Dest->push_back(m_cClose);
            oIt++;
        }
        else if ((*oIt)->m_iType == clData::C_iText)
        {
            bError = !FUN_00559150((const clDataStr *)(*oIt), po_Dest);
            oIt++;
        }
        else if ((*oIt)->m_iType == clData::C_iLong)
        {
            bError = !FUN_00559230((const clDataLong *)(*oIt), po_Dest);
            oIt++;
        }
        else if ((*oIt)->m_iType == clData::C_iBytes)
        {
            bError = !FUN_00559370((const clDataBin *)(*oIt), po_Dest);
            oIt++;
        }
        else
        {
            bError = true;
        }
    }
    return bError ? false : true;
}

bool clDataSerialize::FUN_00559150(const clDataStr *po_Text, clDataBin *po_Dest)
{
    po_Dest->push_back(m_cText);
    po_Dest->insert(po_Dest->end(), po_Text->begin(), po_Text->end());
    po_Dest->push_back(0);
    return true;
}

bool clDataSerialize::FUN_00559230(const clDataLong *po_Long, clDataBin *po_Dest)
{
    po_Dest->push_back(m_cLong);
    for (unsigned int uiByte = 0; uiByte < sizeof(po_Long->m_ulNetValue); uiByte++)
        po_Dest->push_back(po_Long->fn_cUnknownInlinedNetByte(uiByte));
    return true;
}

bool clDataSerialize::FUN_00559370(const clDataBin *po_Data, clDataBin *po_Dest)
{
    bool bError = false;

    if (po_Data->size() <= 0xFFFFFFFF)
    {
        unsigned long ulSize = htonl(po_Data->size());

        po_Dest->push_back(m_cBytes);
        po_Dest->push_back((char)((unsigned char *)&ulSize)[0]);
        po_Dest->push_back((char)((unsigned char *)&ulSize)[1]);
        po_Dest->push_back((char)((unsigned char *)&ulSize)[2]);
        po_Dest->push_back((char)((unsigned char *)&ulSize)[3]);
        po_Dest->insert(po_Dest->end(), po_Data->begin(), po_Data->end());
    }
    else
        bError = true;
    return bError ? false : true;
}

#include "NET/netgamedatainl.hpp"
