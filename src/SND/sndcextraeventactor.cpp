#include <math.h>
#include "SND/sndclink.hpp"

extern float int2dB(int s32_volume);
extern usnd::smap<int, CExtraEventActor *, usnd::less<int> > &FUN_00476180(void);

/* 0x00467560 */
CExtraEventActor::~CExtraEventActor()
{
    usnd::smap<int, CExtraEventActor *, usnd::less<int> > &ro_Actors = FUN_00476180();
    usnd::smap<int, CExtraEventActor *, usnd::less<int> >::iterator it;

    for (it = ro_Actors.begin(); it != ro_Actors.end(); it++)
    {
        if ((*it).second == this)
        {
            ro_Actors.erase(it);
            break;
        }
    }
    delete mpoVolumeModifier;
    delete mpoPitchModifier;
    delete mpoActorObj;
}

CRolloffParam FUN_004675F0(const RollOffParam &ro_RollOff)
{
    float f_Saturation = ro_RollOff.rDistSatur / 65536.0f;
    float f_Stabilisation = ro_RollOff.rDistBackGround / 65536.0f;

    float f_Volume;
    if (f_Stabilisation < f_Saturation * 8.0f)
        f_Volume = int2dB(0);
    else
    {
        f_Stabilisation = f_Saturation * 8.0f;
        f_Volume = int2dB(0);
    }
    return CRolloffParam(f_Saturation, f_Stabilisation, f_Volume);
}

/* 0x00467660 */
unsigned char CExtraEventActor::mfn_bApplyRollOff(void)
{
    unsigned char bNoObject = ms32ACPObjectId == -1;
    RollOffParam stRollOff;

    if (!bNoObject && mpoActorType->mstIActor.pfnRollOff(ms32ACPObjectId, ms32ACPChannelId, &stRollOff))
    {
        if (stRollOff.rDistBackGround != mstRollOff.rDistBackGround || stRollOff.rDistSatur != mstRollOff.rDistSatur)
        {
            mpoActorObj->fv_vExecCmd(0x44C, &FUN_004675F0(stRollOff));
            mstRollOff.rDistBackGround = stRollOff.rDistBackGround;
            mstRollOff.rDistSatur = stRollOff.rDistSatur;
        }
        bNoObject = 1;
    }
    return bNoObject;
}

/* 0x004676F0 */
unsigned char CExtraEventActor::mfn_bApplySectorActivation(void)
{
    CLinkMicroCont::iterator it;
    unsigned char b_Answer = 1;

    if (ms32ACPObjectId != -1)
    {
        b_Answer = 0;
        for (it = CLinkMicroCont::mfn_roGetInstance().begin(); !b_Answer && it != CLinkMicroCont::mfn_roGetInstance().end(); ++it)
        {
            int s32_MicroId = (*it).first;

            b_Answer |= mpoActorType->mstIActor.pfnMicroLink(ms32ACPObjectId, ms32ACPChannelId, s32_MicroId) != 0;
        }

        if (!b_Answer && !mbAllSoundPaused)
        {
            mpoActorObj->fv_vExecCmd(2, NULL);
            mbAllSoundPaused = 1;
        }
        else if (b_Answer && mbAllSoundPaused)
        {
            mpoActorObj->fv_vExecCmd(3, NULL);
            mbAllSoundPaused = 0;
        }
    }
    return b_Answer;
}

/* 0x004677B0 */
unsigned char CExtraEventActor::mfn_bApplyAllParams(unsigned char bForce)
{
    unsigned char b_Answer = 1;
    CActorProgramContext &ro_Context = mpoActorObj->FUN_004649C0();

    if (ms32RefreshChannel == 0)
    {
        unsigned char bApply;

        ms32RefreshChannel = 0;
        b_Answer = ms32ACPObjectId == -1;
        bApply = ro_Context.fv_bAreThereRunningObjs() || bForce;
        if (!b_Answer && bApply && !mbWaitForKill)
        {
            mbWaitForKill = !mfn_bApplyPositionAndVelocity();
            mbWaitForKill = !mfn_bApplyRollOff() && mbWaitForKill ? 1 : 0;
            if (mbWaitForKill)
                mpoActorObj->fv_vExecCmd(1, NULL);
            mfn_bApplySectorActivation();
            b_Answer = 1;
        }
        if (bApply)
            mpoActorObj->f_vRefresh();
    }
    else
        ms32RefreshChannel--;
    return b_Answer;
}

/* 0x00467870 */
unsigned char CExtraEventActor::mfn_bApplyPositionAndVelocity(void)
{
    unsigned char b_Answer = ms32ACPObjectId == -1;
    struct _stVector stPos;
    struct _stVector stVelocity;

    if (!b_Answer && mpoActorType->mstIActor.pfnPosition(ms32ACPObjectId, ms32ACPChannelId, &stPos))
    {
        C3DParam &ro_Params = mpoActorObj->f_roGet3DParams();
        V3Ds o_Pos;

        o_Pos.fX = (float)(stPos.f32x * 1.0);
        o_Pos.fY = (float)(stPos.f32y * 1.0);
        o_Pos.fZ = (float)(stPos.f32z * 1.0);
        b_Answer = 1;
        if (o_Pos.fX != ro_Params.m_oPos.fX || o_Pos.fY != ro_Params.m_oPos.fY || o_Pos.fZ != ro_Params.m_oPos.fZ)
            mpoActorObj->fv_vSetPos(o_Pos.fX, o_Pos.fY, o_Pos.fZ);
        if (meExtraCoeff && mpoActorType->mstIActor.pfnVelocity(ms32ACPObjectId, ms32ACPChannelId, &stVelocity))
        {
            float f_X = (float)(stVelocity.f32x * 1.0);
            float f_Y = (float)(stVelocity.f32y * 1.0);
            float f_Z = (float)(stVelocity.f32z * 1.0);

            if (f_X != ro_Params.m_oSpeed.fX || f_Y != ro_Params.m_oSpeed.fY || f_Z != ro_Params.m_oSpeed.fZ)
            {
                float fDist = (float)sqrt(f_X * f_X + f_Y * f_Y + f_Z * f_Z);
                float f32_Value = fDist * mfCoeffA + mfCoeffB;

                switch (meExtraCoeff)
                {
                case 3:
                    mpoVolumeModifier->f_vSetValue(int2dB((int)f32_Value));
                    break;
                case 2:
                    mpoPitchModifier->f_vSetValue(f32_Value);
                    break;
                case 4:
                    mpoVolumeModifier->f_vSetValue(f32_Value);
                    mpoPitchModifier->f_vSetValue(fDist * mfCoeffC + mfCoeffD);
                    break;
                }
            }
        }
    }
    return b_Answer;
}

/* 0x00467E90 */
unsigned char CExtraEventActor::mfn_bExecute(int s32_CmdId, const CUUID &ro_Id)
{
    usnd::slist<CResObj *> o_ResObjs;
    usnd::slist<CResObj *>::iterator it;
    unsigned char b_Answer = 0;

    mpoActorObj->FUN_004649C0().fv_uiGetAllRunningObjs(o_ResObjs);
    for (it = o_ResObjs.begin(); it != o_ResObjs.end(); it++)
    {
        CResObj *po_ResObj = *it;

        if (ro_Id == po_ResObj->FUN_0046D3C0().m_oId)
        {
            po_ResObj->fv_vExecCmd(s32_CmdId, NULL);
            b_Answer = 1;
            break;
        }
    }
    return b_Answer;
}
