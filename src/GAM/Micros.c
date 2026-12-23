#include <string.h>
#include "GAM.h"
#include "SND/SND.h"
#include "POS.h"
#include "MEC.h"
#include "GAM/Always.h"
#include "GAM/Actions/MSSound.h"
#include "SCT/Sector.h"
#include "GAM/Actions/SectInfo.h"
#include "GAM/Micros.h"
#include "SCT/SectExt.h"
#include "GAM/Actions/MS_Micro.h"
#include "MTH/MTH_Real.h"
#include "SND/sndreal.h"
#include "SND/sndldbin.h"
#include "SND/Specif/PC_Sndldbin.h"
#include "SND/sndspace.h"
#include "HIE/HieSpObj.h"

extern unsigned char fn_u8RetObjectReverbNull(int s32_ObjectId);
extern int fn_bObjectTypeAnimationLink(int objet, int micro);
extern int fn_bObjectTypeAnimationLinkBis(int s32_Unused, int s32_ObjectId, int s32_MicroId);
extern void fn_vRetObjectExtraCoefNull(int s32_Unused, SND_tduRefEvt u_Unused, int* pr_Pitch, int* pr_Pan, int* pr_Vol);
extern int fn_bRetObjectLinkBisNull(int s32_ObjectId, int s32_MicroId, int s32_InfoId);

extern int fn_s32ObjectTypeAnimationVX(int s32_ObjectId);
extern int fn_s32ObjectTypeAnimationVY(int s32_ObjectId);
extern int fn_s32ObjectTypeAnimationVZ(int s32_ObjectId);
extern int fn_bObjectTypeAnimationVelocity(int s32_ObjectId, int s32_ChannelId, _stVector* pst_Vector);

unsigned char fn_u8RetObjectReverbNull(int s32_ObjectId)
{
    return 0;
}

void fn_vRetObjectExtraCoefNull(int s32_Unused, SND_tduRefEvt u_Unused, int* pr_Pitch, int* pr_Pan, int* pr_Vol)
{
    if (pr_Pitch != NULL)
        *pr_Pitch = 0x10000;
    if (pr_Pan != NULL)
        *pr_Pan = 0x400000;
    if (pr_Vol != NULL)
        *pr_Vol = 0x400000;
}

int fn_bRetObjectLinkBisNull(int s32_ObjectId, int s32_MicroId, int s32_InfoId)
{
    return 1;
}

int fn_s32ObjectTypeAnimationVX(int s32_ObjectId)
{
    _stVector st_Answer;
    int s32_Answer;

    st_Answer.f32x = 0.0f;
    fn_bObjectTypeAnimationVelocity(s32_ObjectId, -1, &st_Answer);
    s32_Answer = st_Answer.f32x * 65536.0f;
    return s32_Answer;
}

int fn_s32ObjectTypeAnimationVY(int s32_ObjectId)
{
    _stVector st_Answer;
    int s32_Answer;

    st_Answer.f32y = 0.0f;
    fn_bObjectTypeAnimationVelocity(s32_ObjectId, -1, &st_Answer);
    s32_Answer = st_Answer.f32y * 65536.0f;
    return s32_Answer;
}

int fn_s32ObjectTypeAnimationVZ(int s32_ObjectId)
{
    _stVector st_Answer;
    int s32_Answer;

    st_Answer.f32z = 0.0f;
    fn_bObjectTypeAnimationVelocity(s32_ObjectId, -1, &st_Answer);
    s32_Answer = st_Answer.f32z * 65536.0f;
    return s32_Answer;
}

int fn_bObjectTypeAnimationLinkBis(int s32_Unused, int s32_ObjectId, int s32_MicroId)
{
    return fn_bObjectTypeAnimationLink(s32_Unused, s32_MicroId);
}

void GAM_fn_vSaveBlockEventSlotMemory(SND_tdstBlockEvent* pst_BlockEvent, int s32_Index)
{
    ga_pstBlockEventSlotMemory[s32_Index] = (int)pst_BlockEvent;
}

SND_tdstBlockEvent* GAM_p_stGetBlockEventSlotMemory(int s32_Index)
{
    return (SND_tdstBlockEvent*)ga_pstBlockEventSlotMemory[s32_Index];
}
