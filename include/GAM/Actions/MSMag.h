#ifndef RAYMAN2_GAM_MSMAG_H
#define RAYMAN2_GAM_MSMAG_H

#define MAGNETOFF                   0
#define MAGNETON                    1
#define MAGNETGROWING               2
#define MAGNETRECOVERING            3

#define MAGNET_STRENGTH_MODIFIED    1
#define MAGNET_NEARFAR_MODIFIED     2
#define MAGNET_POSITION_MODIFIED    4

#if defined(D_MSMagnet_StructureDefine)
#include "MTH/MTH3D.h"
#include "ACP/ACP_types.h"
#include "MGT/MGTStruc.h"

struct tdstMSMagnet_
{
    MTH_tdxReal                         xFar;
    MTH_tdxReal                         xNear;
    MTH_tdxReal                         xStrength;
    unsigned char                       status;

    MTH3D_tdstVector                    stPosition;
    unsigned long                       ulDuration;

    ACP_tdxIndex                        xMaxIndexOfMagnetModification;
    MGT_tdxHandleToMagnetModification   d_hMagnetModification[MGT_MAX_NUMBEROF_MODIFIEDOBJECTS];

    unsigned char                       ucModifiedFlags;
};
#endif

typedef struct tdstMSMagnet_ * MS_tdxHandleToMSMagnet;

#include "cpa_expt.h"
#include "GAM/InitEnum.h"
struct tdstEngineObject_;

extern CPA_EXPORT unsigned long fn_ulMSMagnetSizeOf();
extern CPA_EXPORT void fn_vMSMagnetAlloc(struct tdstEngineObject_ *p_stObject);
extern CPA_EXPORT MS_tdxHandleToMSMagnet fn_h_MSMagnetRealAlloc();
extern CPA_EXPORT void fn_vMSMagnetFree(struct tdstEngineObject_ *p_stObject);
extern CPA_EXPORT void fn_vMSMagnetInit(struct tdstEngineObject_ *p_stObject,enum tdeObjectTreeInit_ eObjectInit);
extern CPA_EXPORT void fn_vMSMagnetDesinit(struct tdstEngineObject_ *p_stObject,enum tdeObjectTreeInit_ eObjectInit);
extern CPA_EXPORT void fn_vMSMagnetCopyClone(struct tdstEngineObject_ * _p_stObjectDest,struct tdstEngineObject_ * _p_stObjectSrc);

float         __cdecl fn_xMSMagnetGetFar(MS_tdxHandleToMSMagnet h_MSMagnet);
void          __cdecl fn_vMSMagnetSetFar(MS_tdxHandleToMSMagnet h_MSMagnet, float xValue);
float         __cdecl fn_xMSMagnetGetNear(MS_tdxHandleToMSMagnet h_MSMagnet);
void          __cdecl fn_vMSMagnetSetNear(MS_tdxHandleToMSMagnet h_MSMagnet, float xValue);
float         __cdecl fn_xMSMagnetGetStrength(MS_tdxHandleToMSMagnet h_MSMagnet);
void          __cdecl fn_vMSMagnetSetStrength(MS_tdxHandleToMSMagnet h_MSMagnet, float xValue);
unsigned char __cdecl fn_lMSMagnetGetStatus(MS_tdxHandleToMSMagnet h_MSMagnet);
void          __cdecl fn_vMSMagnetSetStatus(MS_tdxHandleToMSMagnet h_MSMagnet, unsigned char xValue);
unsigned long __cdecl fn_ulMSMagnetGetDuration(MS_tdxHandleToMSMagnet h_MSMagnet);
void          __cdecl fn_vMSMagnetSetDuration(MS_tdxHandleToMSMagnet h_MSMagnet, unsigned long ulDuration);

void          __cdecl fn_vMSMagnetAddMagnetModification(MS_tdxHandleToMSMagnet h_MSMagnet, void *h_MagnetModif);
void          __cdecl fn_vMSMagnetDeleteMagnetModification(MS_tdxHandleToMSMagnet h_MSMagnet, void *h_MagnetModif);
void          __cdecl fn_vMSMagnetFreeInitValueSAI(MS_tdxHandleToMSMagnet _h_MSMagnet);
void          __cdecl fn_vMSMagnetSetNearFarModification(MS_tdxHandleToMSMagnet h_MSMagnet, unsigned char _bModified);
void          __cdecl fn_vMSMagnetSetStrengthModification(MS_tdxHandleToMSMagnet h_MSMagnet, unsigned char _bModified);

#include "MGT/MGTStruc.h"
extern MGT_tdxHandleToMagnetModification fn_hMSMagnetGetMagnetModification(MS_tdxHandleToMSMagnet h_MSMagnet, ACP_tdxIndex xIndex );
extern struct MTH3D_tdstVector_ *fn_hMSMagnetGetPosition(MS_tdxHandleToMSMagnet h_MSMagnet);
extern void fn_vMSMagnetSetPosition(MS_tdxHandleToMSMagnet h_MSMagnet,struct MTH3D_tdstVector_ *stPosition);
extern ACP_tdxBool		fn_bMSMagnetIsNearFarModified(MS_tdxHandleToMSMagnet h_MSMagnet);
extern ACP_tdxBool		fn_bMSMagnetIsStrengthModified(MS_tdxHandleToMSMagnet h_MSMagnet);
extern void				fn_vMSMagnetSetPositionModification(MS_tdxHandleToMSMagnet h_MSMagnet,ACP_tdxBool _bModified);
extern ACP_tdxBool		fn_bMSMagnetIsPositionModified(MS_tdxHandleToMSMagnet h_MSMagnet);

#endif
