#include <math.h>
#include "SND/sndcmicromanager.hpp"
#include "SND/sndsingleinst.hpp"

using namespace usnd;

SND_M_SingleInst(CMicroManager)

CMicroManager &DAT_00626CFC = SND_M_LookupSingleInst(CMicroManager);

usnd::CMicroManager::CMicroManager(void)
{
}

/* 0x00470690 */
usnd::CMicroManager::~CMicroManager()
{
}

/* 0x004706A0 */
CMicroManager &usnd::CMicroManager::fs_roGetInst(void)
{
    static CMicroManager &ro_Inst = SND_M_LookupSingleInst(CMicroManager);

    return ro_Inst;
}

void usnd::CMicroManager::fv_vConvertParams3Dto2D(C2DParams &ro_2D, const C3DParam &ro_3D, CRolloffParam &ro_Rolloff)
{
    if (m_oMicrophones.m_oMicrophones.size() == 0)
    {
        ro_2D.m_fPan = 0.5f;
        ro_2D.m_fVol = 0.0f;
        ro_2D.m_fPitch = 1.0f;
        ro_2D.m_fUnknownC = 0.5f;
        return;
    }
    if (m_oMicrophones.m_oMicrophones.size() == 1)
    {
        f_vConvertParams3Dto2DFor1Micro(ro_2D, ro_3D, ro_Rolloff, *m_oMicrophones.m_oMicrophones.begin());
        return;
    }

    float fVol = -100.0f;
    float fSum = 0.0f;
    float fPan = 0.0f;
    float fUnknownC = 0.0f;
    float fPitch = 0.0f;

    for (CMicrophones::iterator o_It = m_oMicrophones.m_oMicrophones.begin(); o_It != m_oMicrophones.m_oMicrophones.end(); ++o_It)
    {
        f_vConvertParams3Dto2DFor1Micro(ro_2D, ro_3D, ro_Rolloff, *o_It);
        if (fVol < ro_2D.m_fVol)
            fVol = ro_2D.m_fVol;

        float fWeight = exp(ro_2D.m_fVol);

        fSum += fWeight;
        fPan += ro_2D.m_fPan * fWeight;
        fUnknownC += ro_2D.m_fUnknownC * fWeight;
        fPitch += ro_2D.m_fPitch * fWeight;
    }
    if (fSum != 0.0f)
    {
        float fInverse = 1.0f / fSum;

        ro_2D.m_fPan = fPan * fInverse;
        ro_2D.m_fUnknownC = fUnknownC * fInverse;
        ro_2D.m_fPitch = fPitch * fInverse;
    }
    else
    {
        ro_2D.m_fVol = -100.0f;
        ro_2D.m_fPan = 0.5f;
        ro_2D.m_fPitch = 1.0f;
        ro_2D.m_fUnknownC = 0.5f;
    }
    ro_2D.m_fVol = fVol;
}

unsigned int usnd::CMicroManager::fv_uiGetNbMicrophones(void)
{
    return m_oMicrophones.m_oMicrophones.size();
}

/* 0x004708A0 */
void usnd::CMicroManager::f_vConvertParams3Dto2DFor1Micro(C2DParams &ro_2D, const C3DParam &ro_3D, CRolloffParam &ro_Rolloff, CMicrophone *po_Microphone)
{
    V3Ds o_Dist(ro_3D.m_oPos);

    o_Dist -= po_Microphone->m_oPos;

    float fVol = ro_Rolloff.f_fGetVolumeFromDistance(sqrt(o_Dist.fZ * o_Dist.fZ + o_Dist.fX * o_Dist.fX + o_Dist.fY * o_Dist.fY));
    float fPan = po_Microphone->f_fGetObjectPan(ro_3D.m_oPos);
    float fSpace = po_Microphone->f_fGetObjectSpace(ro_3D.m_oPos);
    float fPitch = FUN_00470950(po_Microphone, ro_3D);

    ro_2D.m_fPan = fPan;
    ro_2D.m_fPitch = fPitch;
    ro_2D.m_fUnknownC = fSpace;
    ro_2D.m_fVol = fVol;
}

float usnd::CMicroManager::FUN_00470950(const C3DParam *po_Microphone, const C3DParam &ro_3D)
{
    return 1.0f;
}
