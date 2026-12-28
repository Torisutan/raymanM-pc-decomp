#include "NET/netgamesocket.hpp"
#include "NET/netgame.hpp"

clRcvElement::clRcvElement(unsigned char ucUnknown4, unsigned char ucUnknown5, short wUnknown6, clMessage *po_Message)
{
    m_ucUnknown4 = ucUnknown4;
    m_ucUnknown5 = ucUnknown5;
    m_wUnknown6 = wUnknown6;
    m_poMessage = po_Message;
}

clRcvElement::~clRcvElement()
{
    delete m_poMessage;
}

clRcvMsgQueue::clRcvMsgQueue(void)
{
    m_wNb = 0;
}

bool clRcvMsgQueue::FUN_00572880(short wSender, const char *p_cData)
{
    clMessage    *po_Message;
    clRcvElement *po_New;
    clRcvElement *po_Element;
    unsigned char ucPriority;
    bool          bLast;
    bool          bDone;
    bool          bFound;
    bool          bBefore;
    bool          bSame;
    bool          bElementLast;
    unsigned char ucElementPriority;
    iterator      oIt;

    switch (FUN_0056FDB0(p_cData))
    {
        case 0:
            po_Message = FUN_00570440((char *)p_cData);
            break;
        case 1:
            po_Message = FUN_00572360((char *)p_cData);
            break;
        default:
            po_Message = NULL;
            break;
    }
    if (!po_Message)
    {
        FUN_00576520("Erreur decodage message\n");
        return false;
    }
    po_New = new clRcvElement(po_Message->m_ucUnknown8, po_Message->m_ucUnknownA, wSender, po_Message);
    ucPriority = po_Message->m_ucUnknownA & 0x1F;
    bLast = (po_Message->m_ucUnknownA & 0x20) > 0;
    bDone = false;
    for (oIt = begin(); oIt != end() && !bDone;)
    {
        po_Element = *oIt;
        bSame = po_Message->m_ucUnknown8 == po_Element->m_ucUnknown4;
        ucElementPriority = po_Element->m_ucUnknown5 & 0x1F;
        bSame &= ucPriority == ucElementPriority;
        bSame &= wSender == po_Element->m_wUnknown6;
        bElementLast = (po_Element->m_ucUnknown5 & 0x20) > 0;
        if (bElementLast & bSame)
        {
            oIt = erase(oIt);
            m_wNb--;
            bDone = true;
        }
        else
            ++oIt;
    }
    bFound = false;
    bDone = false;
    for (oIt = begin(); oIt != end() && !bDone; ++oIt)
    {
        po_Element = *oIt;
        ucElementPriority = po_Element->m_ucUnknown5 & 0x1F;
        bElementLast = (po_Element->m_ucUnknown5 & 0x20) > 0;
        bBefore = ucPriority > ucElementPriority;
        if (!bBefore && ucPriority == ucElementPriority)
        {
            bBefore = bLast > bElementLast;
            if (!bBefore && bLast == bElementLast)
                bBefore = wSender > po_Element->m_wUnknown6;
        }
        if (bFound)
        {
            if (!bBefore)
            {
                insert(oIt, po_New);
                bDone = true;
            }
        }
        else if (bBefore)
            bFound = true;
    }
    if (!bDone)
        push_back(po_New);
    m_wNb++;
    return true;
}

clMessage *clRcvMsgQueue::FUN_00572AA0(void)
{
    if (!empty())
    {
        clMessage *po_Message = front()->m_poMessage;

        front()->m_poMessage = NULL;
        erase(begin());
        m_wNb--;
        return po_Message;
    }
    return NULL;
}

clSendElement::clSendElement(unsigned char ucUnknown4, unsigned char ucUnknown5, short wUnknown6, char *p_cData, int iSize)
{
    m_ucUnknown4 = ucUnknown4;
    m_ucUnknown5 = ucUnknown5;
    m_wUnknown6 = wUnknown6;
    m_p_cData = p_cData;
    m_iSize = iSize;
}

clSendElement::~clSendElement()
{
    if (m_p_cData)
        FUN_0049CB70(m_p_cData);
}

clSendMsgQueue::clSendMsgQueue(void)
{
    m_wNb = 0;
}

bool clSendMsgQueue::FUN_00572BB0(short wSender, clMessage *po_Message)
{
    char          *p_cData;
    int            iSize;
    clSendElement *po_New;
    clSendElement *po_Element;
    unsigned char  ucPriority;
    bool           bLast;
    bool           bDone;
    bool           bFound;
    bool           bBefore;
    bool           bSame;
    bool           bElementLast;
    unsigned char  ucElementPriority;
    iterator       oIt;

    p_cData = po_Message->fv_p_cUnknown1(&iSize);
    po_New = new clSendElement(po_Message->m_ucUnknown8, po_Message->m_ucUnknownA, wSender, p_cData, iSize);
    ucPriority = po_Message->m_ucUnknownA & 0x1F;
    bLast = (po_Message->m_ucUnknownA & 0x20) > 0;
    bDone = false;
    for (oIt = begin(); oIt != end() && !bDone;)
    {
        po_Element = *oIt;
        bSame = po_Message->m_ucUnknown8 == po_Element->m_ucUnknown4;
        ucElementPriority = po_Element->m_ucUnknown5 & 0x1F;
        bSame &= ucPriority == ucElementPriority;
        bSame &= wSender == po_Element->m_wUnknown6;
        bElementLast = (po_Element->m_ucUnknown5 & 0x20) > 0;
        if (bElementLast & bSame)
        {
            oIt = erase(oIt);
            m_wNb--;
            bDone = true;
        }
        else
            ++oIt;
    }
    bFound = false;
    bDone = false;
    for (oIt = begin(); oIt != end() && !bDone; ++oIt)
    {
        po_Element = *oIt;
        ucElementPriority = po_Element->m_ucUnknown5 & 0x1F;
        bElementLast = (po_Element->m_ucUnknown5 & 0x20) > 0;
        bBefore = ucPriority > ucElementPriority;
        if (!bBefore && ucPriority == ucElementPriority)
        {
            bBefore = bLast > bElementLast;
            if (!bBefore && bLast == bElementLast)
                bBefore = wSender >= po_Element->m_wUnknown6;
        }
        if (bFound && !bBefore)
        {
            insert(oIt, po_New);
            bDone = true;
        }
        else if (bBefore)
            bFound = true;
    }
    if (!bDone)
        push_back(po_New);
    m_wNb++;
    return true;
}

char *clSendMsgQueue::FUN_00572DB0(int iMaxSize, int *p_iSize)
{
    char    *p_cData = NULL;
    int      iTotal = 0;
    short    wNb = 0;
    bool     bDone = false;
    iterator oIt;

    for (oIt = begin(); oIt != end() && !bDone; ++oIt)
    {
        if (iTotal + (*oIt)->m_iSize >= iMaxSize)
        {
            if (iTotal == 0)
            {
                iTotal = (*oIt)->m_iSize;
                wNb++;
            }
            bDone = true;
        }
        else
        {
            iTotal += (*oIt)->m_iSize;
            wNb++;
        }
    }
    if (iTotal != 0)
    {
        p_cData = (char *)FUN_0049CB30(iTotal);
        int   iPos = 0;
        short wIndex = 0;

        for (oIt = begin(); oIt != end() && wIndex < wNb; ++oIt)
        {
            memcpy(p_cData + iPos, (*oIt)->m_p_cData, (*oIt)->m_iSize);
            iPos += (*oIt)->m_iSize;
            wIndex++;
        }
        *p_iSize = iTotal;
    }
    else
        *p_iSize = 0;
    return p_cData;
}

bool clSendMsgQueue::FUN_00572EA0(int iSize)
{
    int      iDone = 0;
    iterator oIt = begin();

    while (oIt != end() && iDone <= iSize)
    {
        iDone += (*oIt)->m_iSize;
        if (iDone <= iSize)
        {
            oIt = erase(oIt);
            m_wNb--;
        }
    }
    return true;
}
