#include "SND/sndcmicromanager.hpp"

using namespace usnd;

/* 0x0047AAF0 */
usnd::CMicroFactory::~CMicroFactory()
{
    CMicrophones::iterator o_It;

    for (o_It = m_oMicrophones.begin(); o_It != m_oMicrophones.end(); o_It++)
        delete *o_It;
}

/* 0x0047ACC0 */
CMicrophone *usnd::CMicroFactory::f_poCreateMicrophone(void)
{
    CMicrophone *po_Microphone = new CMicrophone;
    CMicroFactoryNotifTargets::iterator o_It;

    m_oMicrophones.insert(po_Microphone);
    for (o_It = m_oNotifTargets.begin(); o_It != m_oNotifTargets.end(); ++o_It)
        (*o_It)->fv_vUnknown0(po_Microphone);
    return po_Microphone;
}

/* 0x0047AD90 */
bool usnd::CMicroFactory::f_bDeleteMicrophone(CMicrophone *po_Microphone)
{
    if (m_oMicrophones.find(po_Microphone) == m_oMicrophones.end())
        return false;
    m_oMicrophones.erase(po_Microphone);

    CMicroFactoryNotifTargets::iterator o_It;

    for (o_It = m_oNotifTargets.begin(); o_It != m_oNotifTargets.end(); ++o_It)
        (*o_It)->fv_vUnknown4(po_Microphone);
    delete po_Microphone;
    return true;
}
