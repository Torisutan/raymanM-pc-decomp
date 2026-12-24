#include <math.h>
#include "SND/sndcmicromanager.hpp"
#include "SND/sndsingleinst.hpp"

using namespace usnd;

SND_M_SingleInst(CMicroManager)

CMicroManager &DAT_00626CFC = SND_M_LookupSingleInst(CMicroManager);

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
