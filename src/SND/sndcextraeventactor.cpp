#include <math.h>
#include "SND/sndclink.hpp"

extern "C" void __stdcall SND_fn_vGetDefaultRollOff(RollOffParam *rolloff);

class CEventActorMap : public usnd::smap<int, CExtraEventActor *, usnd::less<int> >
{
public:
    unsigned char FUN_00476260(CVar *po_Var, CExtraEventActor *po_Actor);
};

extern CEventActorMap &FUN_00476180(void);

extern unsigned char FUN_00467CB0(const CResData &ro_ResData, CActorProgramContext &ro_Context);

/* 0x00467560 */
CExtraEventActor::~CExtraEventActor()
{
    CEventActorMap &ro_Actors = FUN_00476180();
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

/* 0x00467A00 */
unsigned char CExtraEventActor::mfn_bPlay(const CEventResData &ro_EventResData, int s32_EventId, void (__stdcall *pfn_Proc)(int))
{
    unsigned char b_Answer = 0;
    CResData *po_ResData;

    ms32RefreshChannel = 0;
    po_ResData = ro_EventResData.m_pTargetRes ? ro_EventResData.m_pTargetRes->m_poObj : NULL;
    if (po_ResData)
    {
        CActorProgramContext &ro_Context = mpoActorObj->FUN_004649C0();

        if (FUN_00467CB0(*po_ResData, ro_Context))
        {
            usnd::sstring o_Name;
            CResObj *po_ResObj = po_ResData->fv_poCreateResObj();

            if (po_ResObj && FUN_0046D310(s32_EventId, o_Name))
            {
                ro_Context.fv_vAddRunningObj(*po_ResObj, o_Name, 0, NULL);
                if (ro_EventResData.m_eEventType != 6)
                {
                    po_ResObj->fv_vExecCmd(0, NULL);
                    if (pfn_Proc)
                        CLinkCallbackResObjCont::mfn_roGetInstance().FUN_0046D910(*mpoActorObj, *po_ResObj, s32_EventId, pfn_Proc);
                }
                else
                {
                    int s32_StopLowWord = 0;
                    int s32_StopHighWord = 0;
                    int s32_PlayLowWord = 0;
                    int s32_PlayHighWord = 0;
                    stMiniStackDesc st_Stack[4] = {
                        {1, &s32_StopLowWord},
                        {1, &s32_StopHighWord},
                        {1, &s32_PlayLowWord},
                        {1, &s32_PlayHighWord},
                    };
                    CEventResData *po_EventResData;
                    static usnd::sstring o_Handler("OnGetStopNGoIds");

                    mpoActorObj->fv_vCallHandler(o_Handler, st_Stack);
                    ro_Context.fv_vRemoveRunningObj(*po_ResObj);
                    CUUID o_StopId(s32_StopHighWord, s32_StopLowWord);
                    CUUID o_PlayId(s32_PlayHighWord, s32_PlayLowWord);
                    CIdObjPtrMgr &ro_Mgr = CIdObjPtrMgr::fs_roGetInst();
                    po_EventResData = (CEventResData *)ro_Mgr.f_poGetIdObj(o_PlayId);
                    mfn_bExecute(1, o_StopId);
                    if (po_EventResData)
                        mfn_bPlay(*po_EventResData, s32_EventId, pfn_Proc);
                }
                b_Answer = 1;
            }
        }
    }
    return b_Answer;
}

unsigned char FUN_00467CB0(const CResData &ro_ResData, CActorProgramContext &ro_Context)
{
    CClassInfo &ro_ClassInfo = ro_ResData.fv_roGetClassInfo();
    unsigned char b_Answer = 1;
    static usnd::sstring o_ProgramResData("CProgramResData");

    if (ro_ClassInfo.FUN_00477E50(o_ProgramResData))
    {
        static usnd::sstring o_IsTheme("OnIsTheme");
        CProgramResData &ro_Program = (CProgramResData &)ro_ResData;
        CHandlerMap::iterator it_Handler = ro_Program.m_oHandlerIds.find(o_IsTheme);
        unsigned int uiHandlerId = it_Handler == ro_Program.m_oHandlerIds.end() ? ro_Program.m_oHandlerIds.size() : (*it_Handler).second;

        if (uiHandlerId != ro_Program.m_oHandlerIds.size())
        {
            usnd::slist<CResObj *> o_ResObjs;
            usnd::slist<CResObj *>::iterator it;

            ro_Context.fv_uiGetAllRunningObjs(o_ResObjs);
            for (it = o_ResObjs.begin(); it != o_ResObjs.end(); it++)
            {
                if (ro_ResData.m_oId == (*it)->FUN_0046D3C0().m_oId)
                {
                    b_Answer = 0;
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
