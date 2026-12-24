#ifndef SND_SNDCLINK_HPP
#define SND_SNDCLINK_HPP

extern "C" {
#include "SND.h"
}

#include "SND/slist.hpp"
#include "SND/sstring.hpp"
#include "SND/sndvar.hpp"

using namespace usnd;

extern "C" long __stdcall SND_fn_s32GetSoundHandleState(long s32_ObjectId, long s32_TypeId, long s32_HandleId);

class CBoolRefParam
{
public:
    CBoolRefParam(void);
    CBoolRefParam(int *p_iValue);
    char f_bGetValue(void);
    void f_vSetValue(char bValue);
    int uiRefType;
    union
    {
        int             *p_iValue;
        TTypedVar<char> *poVar;
    } m_uValue;
    int m_uiValue;
};

struct CUUID
{
    int operator==(const CUUID &ro_Id) const { return m_uiHighWord == ro_Id.m_uiHighWord && m_uiLowWord == ro_Id.m_uiLowWord; }
    CUUID(void) {}
    CUUID(unsigned int uiHighWord, unsigned int uiLowWord) : m_uiHighWord(uiHighWord), m_uiLowWord(uiLowWord) {}
    unsigned int m_uiHighWord;
    unsigned int m_uiLowWord;
};

class CResObj;

class CClassInfo
{
public:
    unsigned char FUN_00477E50(const usnd::sstring &ro_Name);
};

class CResData
{
public:
    virtual ~CResData();
    virtual CClassInfo &fv_roGetClassInfo(void) const;
    virtual void fv_vUnknown2(void);
    virtual void fv_vUnknown3(void);
    virtual void fv_vUnknown4(void);
    virtual void fv_vUnknown5(void);
    virtual void fv_vUnknown6(void);
    virtual CResObj *fv_poCreateResObj(void) const;
    CUUID m_oId;
    char  a20_cUnknown[20];
};

class CResObj
{
public:
    virtual ~CResObj();
    virtual void fv_vExecCmd(int s32_CmdId, void *pv_Param);
    CResData &FUN_0046D3C0(void);
};

class CIdObjPtr
{
public:
    char      a12_cUnknown[12];
    CResData *m_poObj;
};

class CEventResData : public CResData
{
public:
    float m_fCoeffA;
    float m_fCoeffB;
    float m_fCoeffC;
    float m_fCoeffD;
    int   m_eEventType;
    CIdObjPtr *m_pTargetRes;
};

typedef usnd::smap<usnd::sstring, unsigned int, usnd::less<usnd::sstring> > CHandlerMap;

class CProgramResData : public CResData
{
public:
    char        a96_cUnknown[96];
    CHandlerMap m_oHandlerIds;
};

class CIdObjPtrMgr
{
public:
    CIdObjPtrMgr(void);
    ~CIdObjPtrMgr();
    static CIdObjPtrMgr &fs_roGetInst(void);
    CResData *f_poGetIdObj(const CUUID &ro_Id);
};

struct stMiniStackDesc
{
    int  iType;
    int *piValue;
};

class CActorProgramContext
{
public:
    virtual void fv_vAddRunningObj(CResObj &ro_Obj, const usnd::sstring &ro_Name, int iUnknown, CResObj *po_Parent);
    virtual void fv_vRemoveRunningObj(CResObj &ro_Obj);
    virtual void fv_vUnknown2(const usnd::sstring &ro_Name, usnd::slist<CResObj *> &ro_Objs);
    virtual void fv_uiGetAllRunningObjs(usnd::slist<CResObj *> &ro_Objs);
    virtual void fv_vUnknown4(void);
    virtual void fv_vUnknown5(void);
    virtual void fv_vAddRunningObjRef(CResObj &ro_Obj);
    virtual void fv_vReleaseRunningObjRef(CResObj &ro_Obj);
    virtual unsigned char fv_bAreThereRunningObjs(void);
    CVarAccess &FUN_0046D3C0(void);
};

class CLinkTypeActor;

struct V3Ds
{
    float fX;
    float fY;
    float fZ;
};

struct C3DDirection
{
    V3Ds m_oFront;
    V3Ds m_oTop;
};

struct C3DParam
{
    V3Ds         m_oPos;
    V3Ds         m_oSpeed;
    C3DDirection m_oDir;
};

class CModifier
{
public:
    virtual void fv_vUnknown0(void);
    virtual void fv_vUnknown1(void);
    virtual void fv_vUnknown2(void);
    virtual void f_vAddVar(TTypedVar<float> &ro_Var, float f_Coeff);
};

class CActorObj
{
public:
    virtual ~CActorObj();
    virtual void fv_vExecCmd(int s32_CmdId, void *pv_Param);
    virtual void fv_vSetPos(float f_X, float f_Y, float f_Z);
    virtual void fv_vCallHandler(const usnd::sstring &ro_Name, void *pv_Data);
    C3DParam &f_roGet3DParams(void);
    void f_vRefresh(void);
    unsigned char f_bExecCmd(int s32_CmdId, void *pv_Param) { fv_vExecCmd(s32_CmdId, pv_Param); return 1; }
    CActorProgramContext &FUN_004649C0(void);
    void FUN_00464D80(const usnd::sstring &ro_Info);
    char      a56_cUnknown[56];
    CModifier m_oPitchModifier;
    char      a88_cUnknown[88];
    CModifier m_oVolModifier;
};

class CExtraEventActor
{
public:
    SND_M_UsndNewDelete
    CExtraEventActor(CActorObj *po_ActorObj, CLinkTypeActor *po_ActorType, int s32_ACPObjectId, int s32_ACPChannelId, int e_ExtraCoeff,
        float f_CoeffA, float f_CoeffB, float f_CoeffC, float f_CoeffD);
    ~CExtraEventActor();
    unsigned char mfn_bIsValid(void)
    {
        unsigned char b_Answer = ms32ACPObjectId == -1;

        if (!b_Answer)
            b_Answer = mstRollOff.rDistBackGround && mstRollOff.rDistSatur;
        return b_Answer;
    }
    unsigned char mfn_bApplyRollOff(void);
    unsigned char mfn_bApplySectorActivation(void);
    unsigned char mfn_bApplyAllParams(unsigned char bForce);
    unsigned char mfn_bApplyPositionAndVelocity(void);
    unsigned char mfn_bPlay(const CEventResData &ro_EventResData, int s32_EventId, void (__stdcall *pfn_Proc)(int));
    unsigned char mfn_bExecute(int s32_CmdId, const CUUID &ro_Id);
    CActorObj        *mpoActorObj;
    TTypedVar<float> *mpoVolumeModifier;
    TTypedVar<float> *mpoPitchModifier;
    CLinkTypeActor   *mpoActorType;
    int               ms32ACPObjectId;
    int               ms32ACPChannelId;
    int               meExtraCoeff;
    float             mfCoeffA;
    float             mfCoeffB;
    float             mfCoeffC;
    float             mfCoeffD;
    int               ms32RefreshChannel;
    RollOffParam      mstRollOff;
    unsigned char     mbWaitForKill;
    unsigned char     mbAllSoundPaused;
};

class CLinkActor : public usnd::slist<CExtraEventActor *>
{
public:
    SND_M_UsndNewDelete
    CLinkActor(int s32_ObjectId, CLinkTypeActor *po_Type) : ms32ACPObjectId(s32_ObjectId), mpoType(po_Type)
    {
        mfn_poAddExtraEventActorInstance(-1, NULL);
    }
    virtual ~CLinkActor();
    CExtraEventActor *mfn_poGetExtraEventActorInstance(int s32_ChannelId, const CEventResData *po_ResData);
    CExtraEventActor *mfn_poAddExtraEventActorInstance(int s32_ChannelId, const CEventResData *po_ResData);
    unsigned char mfn_bExecuteActorInstance(int s32_CmdId, int s32_ChannelId);
    unsigned char FUN_0046CC30(int s32_CmdId, usnd::slist<int> &ro_Channels);
    unsigned char mfn_bSynchroniseActorInstance(void);
    int             ms32ACPObjectId;
    CLinkTypeActor *mpoType;
};

class CLinkTypeActor : public usnd::smap<int, CLinkActor *, usnd::less<int> >
{
public:
    SND_M_UsndNewDelete
    CLinkTypeActor(TTypedVar<float> &ro_VolumeModifier, int s32_TypeId, int s32_LineId, const tdstAllRetObjectSound *pst_IActor);
    virtual ~CLinkTypeActor();
    CLinkActor *mfn_poGetActorFromIdInTypeActorInstance(int s32_ObjectId);
    CLinkActor *mfn_poAddActorInTypeActorInstance(int s32_ObjectId, int s32_ChannelId);
    unsigned char FUN_00465F70(int s32_ObjectId);
    unsigned char FUN_00466480(usnd::slist<int> &ro_Objects);
    unsigned char FUN_004664D0(void);
    unsigned char mfn_bExecuteActorInTypeActorInstance(int s32_CmdId, int s32_ObjectId);
    unsigned char FUN_00466730(int s32_CmdId, usnd::slist<int> &ro_Objects);
    TTypedVar<float>      &mroVolumeModifier;
    int                    ms32TypeId;
    int                    ms32LineId;
    tdstAllRetObjectSound  mstIActor;
};

struct _stVector
{
    float f32x;
    float f32y;
    float f32z;
};

class CRolloffParam
{
public:
    CRolloffParam(void) {}
    CRolloffParam(float f_Saturation, float f_Stabilisation, float f_Volume);
    float m_fStabilisationDistance;
    float m_fSaturationDistance;
    float m_fStabilisationVolume;
};

class CLinkTypeActorCont : public usnd::smap<int, CLinkTypeActor *, usnd::less<int> >
{
public:
    CLinkTypeActorCont();
    ~CLinkTypeActorCont();
    static CLinkTypeActorCont &mfn_roGetInstance(void);
    CLinkTypeActor *mfn_poGetActorTypeFromId(int s32_TypeId);
    int mfn_s32AddActorType(int s32_VolId, const tdstAllRetObjectSound *pst_IActor);
    unsigned char mfn_bExecuteActorType(int s32_Cmd, int s32_TypeId);
    void mfn_vSetDefaultRolloff(const RollOffParam *pst_RollOff);
    unsigned char FUN_00464070(int s32_Cmd, usnd::slist<int> &ro_Types);
    unsigned char FUN_004640C0(void);
    static RollOffParam moACPRolloff;
    static CRolloffParam moRolloff;
};

class CSoundSemaphoreInfo
{
public:
    SND_M_UsndNewDelete
    CSoundSemaphoreInfo(int s32_ObjectId, int s32_TypeId, int s32_HandleId)
        : ms32ObjectId(s32_ObjectId), ms32TypeId(s32_TypeId), ms32HandleId(s32_HandleId) {}
    int ms32ObjectId;
    int ms32TypeId;
    int ms32HandleId;
};

class CSoundSemaphore : public usnd::smap<int, CSoundSemaphoreInfo *, usnd::less<int> >
{
public:
    SND_M_UsndNewDelete
    CSoundSemaphore(unsigned int u32_ChannelId, unsigned int u32_ChannelSize);
    ~CSoundSemaphore();
    unsigned char mfn_bAddSoundRequest(int s32_ObjectId, int s32_TypeId, int s32_HandleId);
    unsigned char FUN_0046C6F0(int s32_HandleId);
    unsigned int mu32ChannelId;
    unsigned int mu32ChannelSize;
};

class CSoundSemaphoreCont : public usnd::smap<int, CSoundSemaphore *, usnd::less<int> >
{
public:
    CSoundSemaphoreCont();
    ~CSoundSemaphoreCont();
    CSoundSemaphore *mfn_poAddSoundSemaphore(int s32_ChannelId, int s32_ChannelSize);
    CSoundSemaphore *mfn_poFindSoundSemaphore(int s32_ChannelId);
    unsigned char mfn_bRemoveSoundSemaphore(int s32_ChannelId);
    unsigned char mfn_bSynchroSoundSemaphore(void);
    void mfn_vDelete(void);
    static CSoundSemaphoreCont &mfn_roGetInstance(void)
    {
        static CSoundSemaphoreCont oSingleton;
        return oSingleton;
    }
};

class CLinkCallbackResObj
{
public:
    SND_M_UsndNewDelete
    CLinkCallbackResObj(CActorObj &ro_ActorObj, CResObj &ro_ResObj, int s32_Param, void (__stdcall *pfn_Proc)(int));
    ~CLinkCallbackResObj();
    unsigned char mfn_bSynchroCallbackResObj(void);
    CActorObj &mroActorObj;
    CResObj   &mroResObj;
    void     (__stdcall *mpfnProc)(int);
    int        ms32Param;
};

class CLinkCallbackResObjCont : public usnd::slist<CLinkCallbackResObj *>
{
public:
    CLinkCallbackResObjCont(void) : usnd::slist<CLinkCallbackResObj *>(0) {}
    static CLinkCallbackResObjCont &mfn_roGetInstance(void)
    {
        static CLinkCallbackResObjCont o_LinkCallbackResObjCont;
        return o_LinkCallbackResObjCont;
    }
    CLinkCallbackResObj *FUN_0046D910(CActorObj &ro_ActorObj, CResObj &ro_ResObj, int s32_Param, void (__stdcall *pfn_Proc)(int));
    unsigned char mfn_bSynchroCallbackInstance(void);
};

class CMicrophone;

class CMicrophoneCont
{
public:
    CMicrophone *f_poCreateMicrophone(void);
    unsigned char f_bDeleteMicrophone(CMicrophone *po_Microphone);
};

class CMicroManager
{
public:
    CMicroManager(void);
    ~CMicroManager();
    static CMicroManager &fs_roGetInst(void);
    int             lUnknown;
    CMicrophoneCont m_oMicrophones;
};

class CLinkMicro
{
public:
    SND_M_UsndNewDelete
    CLinkMicro(const tdstAllRetMicroSound *pst_IMicro, int s32_MicroId, CMicrophone *po_Micro)
        : mrstIMicro(pst_IMicro), ms32MicroId(s32_MicroId), mroMicro(po_Micro)
    {
        mfn_bApplyPositionAndVelocity();
    }
    unsigned char mfn_bApplyPositionAndVelocity(void);
    const tdstAllRetMicroSound *mrstIMicro;
    int                         ms32MicroId;
    CMicrophone                *mroMicro;
};

class CLinkMicroCont : public usnd::smap<int, CLinkMicro *, usnd::less<int> >
{
public:
    CLinkMicroCont();
    ~CLinkMicroCont();
    static CLinkMicroCont &mfn_roGetInstance(void);
    CLinkMicro *mfn_poGetLinkMicro(int s32_MicroId);
    int mfn_s32AddMicroInstance(void);
    unsigned char mfn_bRemoveMicroInstance(int s32_MicroId);
    unsigned char mfn_bSynchroMicroInstance(void);
    unsigned char mfn_bSetMicroInterface(const tdstAllRetMicroSound *pst_IMicro);
    static tdstAllRetMicroSound mstIMicro;
};

unsigned char fn_bGetVolumeLineModifierString(int s32_LineId, char *sz_Buffer, int s32_Size);
unsigned char fn_bSetVolumeModifier(const char *sz_Name, int s32_Value);
unsigned char fn_bCreateVolumeModifier(const char *sz_Name, float f32x_Volume);
int fn_s32GetVolumeModifier(const char *sz_Name);
unsigned char FUN_0046CF80(const char *sz_Name);
unsigned char FUN_0046D310(int s32_Value, usnd::sstring &ro_Name);
float int2dB(int s32_volume);

#endif
