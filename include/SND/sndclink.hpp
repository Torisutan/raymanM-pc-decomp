#ifndef SND_SNDCLINK_HPP
#define SND_SNDCLINK_HPP

extern "C" {
#include "SND.h"
}

struct smap
{
    void         *p_vHeader;
    unsigned long ulNbElements;
    char          cCompare;
};

class CLinkTypeActor
{
public:
    unsigned char mfn_bExecuteActorInTypeActorInstance(int s32_Cmd, int s32_ObjectId);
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
    float m_fStabilisationDistance;
    float m_fSaturationDistance;
    float m_fStabilisationVolume;
};

class CLinkTypeActorCont
{
public:
    CLinkTypeActorCont();
    ~CLinkTypeActorCont();
    static CLinkTypeActorCont &mfn_roGetInstance(void);
    CLinkTypeActor *mfn_poGetActorTypeFromId(int s32_TypeId);
    int mfn_s32AddActorType(int s32_VolId, const tdstAllRetObjectSound *pst_IActor);
    unsigned char mfn_bExecuteActorType(int s32_Cmd, int s32_TypeId);
    void mfn_vSetDefaultRolloff(const RollOffParam *pst_RollOff);
    static RollOffParam moACPRolloff;
    static CRolloffParam moRolloff;
    smap mstMap;
};

class CSoundSemaphore
{
public:
    unsigned char mfn_bAddSoundRequest(int s32_ObjectId, int s32_TypeId, int s32_HandleId);
    smap  mstMap;
    unsigned int mu32ChannelId;
    unsigned int mu32ChannelSize;
};

class CSoundSemaphoreCont
{
public:
    CSoundSemaphoreCont();
    ~CSoundSemaphoreCont();
    CSoundSemaphore *mfn_poAddSoundSemaphore(int s32_ChannelId, int s32_ChannelSize);
    CSoundSemaphore *mfn_poFindSoundSemaphore(int s32_ChannelId);
    unsigned char mfn_bRemoveSoundSemaphore(int s32_ChannelId);
    void mfn_vDelete(void);
    static CSoundSemaphoreCont &mfn_roGetInstance(void)
    {
        static CSoundSemaphoreCont oSingleton;
        return oSingleton;
    }
    smap mstMap;
};

class CLinkMicroCont
{
public:
    CLinkMicroCont();
    ~CLinkMicroCont();
    static CLinkMicroCont &mfn_roGetInstance(void);
    int mfn_s32AddMicroInstance(void);
    unsigned char mfn_bRemoveMicroInstance(int s32_MicroId);
    unsigned char mfn_bSetMicroInterface(const tdstAllRetMicroSound *pst_IMicro);
    static tdstAllRetMicroSound mstIMicro;
    smap mstMap;
};

unsigned char fn_bGetVolumeLineModifierString(int s32_LineId, char *sz_Buffer, int s32_Size);
unsigned char fn_bSetVolumeModifier(const char *sz_Name, int s32_Value);
unsigned char fn_bCreateVolumeModifier(const char *sz_Name, float f32x_Volume);
int fn_s32GetVolumeModifier(const char *sz_Name);
unsigned char FUN_0046CF80(const char *sz_Name);
float int2dB(int s32_volume);

#endif
