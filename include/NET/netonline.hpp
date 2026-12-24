#ifndef NET_NETONLINE_HPP
#define NET_NETONLINE_HPP

#include "NET/netsession.hpp"
#include "NET/netgameapi.hpp"

struct tdstUnknown0049DC80
{
    NET_M_UnknownNewDelete
    tdstUnknown0049DC80(int iType, int iValue) : m_iType(iType), m_iValue(iValue) {}
    int         m_iType;
    int         m_iValue;
    tdNetString m_oText;
};

struct tdstUnknown0049E310
{
    NET_M_UnknownNewDelete
    tdstUnknown0049E310(void) {}
    int         m_iId;
    int         m_iUnknown4;
    CUnknownVector<int> m_oUnknown8;
    tdNetString m_oName;
    int         m_iUnknown20;
    int         m_iUnknown24;
    int         m_iUnknown28;
    int         m_iUnknown2C;
    tdNetString m_oUnknown30;
    int         m_iUnknown3C;
    tdNetString m_oUnknown40;
    tdNetString m_oUnknown4C;
};

class CUnknown0049E590 : public CUnknown005956FC
{
public:
    NET_M_UnknownNewDelete
    CUnknown0049E590(void);
    virtual ~CUnknown0049E590();
    virtual void fv_vUnknown4(void);
    virtual void fv_vUnknown8(char *szAddress, unsigned short uwPort, char *szName, char *szPassword);
    virtual void fv_vUnknownC(void);
    virtual void fv_vUnknown10(void) {}
    virtual void fv_vUnknown14(void) {}
    virtual bool fv_bUnknown18(int *p_iType, int *p_iValue, tdNetString *p_oText);
    void FUN_0049ED10(tdstUnknown0049DC80 *p_stEvent);
    static CUnknown0049E590 *fn_poGetInlined(void) { return (CUnknown0049E590 *)DAT_006276AC; }
    void fn_vDeleteInlined(CUnknownMap<long, tdstUnknown0049E310 *>::iterator oIt)
    {
        tdstUnknown0049E310 *p_stSession = (*oIt).second;

        m_oById.erase(oIt);

        CUnknownVector<tdstUnknown0049E310 *>::iterator oIt2 = _STL::find(m_oSessions.begin(), m_oSessions.end(), p_stSession);

        if (oIt2 != m_oSessions.end())
            m_oSessions.erase(oIt2);
        delete p_stSession;
        m_bChanged = true;
    }
    void fn_vSetChangedInlined(void) { m_bChanged = true; }
    void fn_vSetConnectedInlined(bool bConnected) { m_bConnected = bConnected; }
    tdNetString                             m_oName;
    tdNetString                             m_oUnknown10;
    CUnknownVector<tdstUnknown0049E310 *>   m_oSessions;
    CUnknownMap<long, tdstUnknown0049E310 *> m_oById;
    CUnknownQueue<tdstUnknown0049DC80 *>    m_oEvents;
    bool                                    m_bChanged;
    bool                                    m_bConnected;
};

#endif
