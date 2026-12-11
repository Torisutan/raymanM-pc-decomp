#pragma once

#include "ACP/ACP_types.h"
#include "HIE/HIE_types.h"
#include "LST/LstDef2.h"
#include "GAM/GAMLst.h"

#ifdef __cplusplus
extern "C" {
#endif

#define C_ucUnknownChannel  ((unsigned char)0xFF)
#define C_wMaskForZoom			((unsigned short)0x8000)

typedef struct tdstAChannel_
{
    HIE_tdstSuperObject  *hSupObject;
    HIE_tdstSuperObject  *hZoomSupObject;
    struct tdstAChannel_ *p_stNextActiveChannel;
    struct tdstAChannel_ *p_stFatherChannel;
    ACP_tdxBool           bControlledChannel;
    ACP_tdxBool           bActiveChannel;
} tdstAChannel;

static __inline CHN_tdxHandleToChannel fn_hGetCSOForChannel(
    CHN_tdxHandleToChannelArray hChannelArray, unsigned short uwChannel)
{
    return &hChannelArray[uwChannel];
}

void __cdecl fn_vInitCSOList(CHN_tdxHandleToChannelArray *p_hChannelArray, unsigned long ulNumberOfChannels);

void __cdecl fn_vFreeCSOList(CHN_tdxHandleToChannelArray *p_hChannelArray);

void __cdecl fn_vUpdateSPOFlagsOfChannelForActivation(HIE_tdstSuperObject *_hSOChannel, ACP_tdxBool _bActivate);

struct tdstEngineObject_;
void __cdecl fn_vTakeControlOfChannel(struct tdstEngineObject_ *_hActor, unsigned short _uwChannel, ACP_tdxBool _bControlled);

void __cdecl fn_vActivateChannel(HIE_tdstSuperObject *_hPerso, unsigned short _uwChannel, ACP_tdxBool _bActivate);

typedef struct tdstMorphChannelList_
{
    LST2_M_DynamicElementDeclaration(CHN_tdxHandleToMorphElement)
    unsigned short uwChannelNumber;
    ACP_tdxIndex   MorphListIndex;
} tdstMorphChannelList;

ACP_tdxIndex __cdecl fn_hMorphListIndex(CHN_tdxHandleToMorphList hMorphList, unsigned short uwChannel);

void __cdecl fn_vPutMorphElementInChannel(CHN_tdxHandleToMorphList hMorphList, unsigned short uwChannel, ACP_tdxIndex IndexOfMorphList);

void __cdecl fn_vRemoveChannelFromMorphList(CHN_tdxHandleToMorphList hMorphList, unsigned short uwChannel);

void __cdecl fn_vFreeMorphList(CHN_tdxHandleToMorphList *p_hMorphList);

#ifdef __cplusplus
}
#endif
