












#define D_Micro_StructureDefine
#define D_Micro_VariableDefine

#include "GAM/STRUCTUR/MemGame.h"
#include <string.h>
#include "GAM.h"
#include "SND/SND.h"
#include "POS.h"
#include "MTH/MTH_flt.h"
#include "MTH/MTH3D.h"
#include "MEC.h"
#include "MEC/DNMRepor.h"
#include "SND/sndreal.h"








#include "GAM/Actions/MS_Micro.h"
#include "GAM/InitEnum.h"


#include "SND/sound3D.h"


#include "ERM/CpaError.h"
#include "GAM/ErrGame.h"
#include "GAM/Macros.h"

#include "GAM/ZeMem.h"

void __cdecl fn_vAddMicro(struct tdstEngineObject_ *hEngObj);


extern void fn_vDeleteMicro(tdstEngineObject* _hEngObj);

extern int fn_bGetMicroVelocity(int s32_ObjectId, _stVector* pst_Vector);
extern int fn_bGetMicroNormal(int s32_ObjectId, _stVector* pst_Vector);
extern int fn_bGetMicroTangent(int s32_ObjectId, _stVector* pst_Vector);


unsigned long fn_ulMicroSizeOf()
{
    return sizeof(struct tdstMicro_);
}

/* 0x0043F630 */
void fn_vMicroAlloc(struct tdstEngineObject_ *p_stObject)
{
	MTH3D_tdstVector stI, stJ, stK;

	if (p_stObject==NULL)
		M_GameFatalError(E_uwGameMiniStructObjectNull);

	if (p_stObject->h_Micro!=NULL)
		M_GameFatalError(E_uwGameMiniStructAllocAlreadyAlloc);

	p_stObject->h_Micro = fn_h_MicroRealAlloc();



	MTH3D_M_vSetVectorElements(&stJ, MTH_C_MinusONE, MTH_C_ZERO, MTH_C_ZERO);
	MTH3D_M_vSetBaseKVector(&stK);
	if (p_stObject -> h_Cineinfo != NULL)
	{

		MTH3D_M_vSetVectorElements(&stI, MTH_C_ZERO, MTH_C_MinusONE, MTH_C_ZERO);
	}
	else
	{

		MTH3D_M_vSetVectorElements(&stI, MTH_C_ZERO, MTH_C_ONE, MTH_C_ZERO);
	}
	MAT_fn_vSetRotationVectors(((MS_tdxHandleToMicro)p_stObject->h_Micro)->hMicroMatrix, &stI, &stJ, &stK);

}


/* 0x0043F700 */
MS_tdxHandleToMicro fn_h_MicroRealAlloc()
{
   MS_tdxHandleToMicro h_MS_Micro;

   h_MS_Micro = (MS_tdxHandleToMicro)M_p_GameMallocInHLM(fn_ulMicroSizeOf());
   h_MS_Micro->hMicroMatrix = GEO_fn_hCreateMatrix();
   return(h_MS_Micro);
}


/* 0x0043F720 */
void __cdecl fn_vMicroFree(struct tdstEngineObject_ *p_stObject)
{
   if (p_stObject==NULL)
      M_GameFatalError(E_uwGameMiniStructObjectNull);

   if (p_stObject->h_Micro==NULL)
      M_GameFatalError(E_uwGameMiniStructNull);

   M_GameFreeInHLM(p_stObject->h_Micro);
}





void fn_vMicroInit(struct tdstEngineObject_ *p_stObject,enum tdeObjectTreeInit_ eObjectInit)
{
   if (p_stObject==NULL)
      M_GameFatalError(E_uwGameMiniStructObjectNull);

   if (p_stObject->h_Micro==NULL)
      M_GameFatalError(E_uwGameMiniStructNull);

   switch(eObjectInit)
   {
    case OTI_WhenGameStart:
     break;
    case OTI_MapLoaded:
    case OTI_ReinitTheMap:
     if (fn_bMicroGetActivationFlag(p_stObject->h_Micro))
      fn_vAddMicro(p_stObject);
     break;
    case OTI_AlwaysCreated:
    case OTI_PlayerDead:
    case OTI_LoadSavedGame:
     break;
   }
}

/* 0x0043F820 */
void fn_vMicroDesinit(struct tdstEngineObject_ *p_stObject, enum tdeObjectTreeInit_ eObjectInit)
{
   if (p_stObject==NULL)
      M_GameFatalError(E_uwGameMiniStructObjectNull);

   if (p_stObject->h_Micro==NULL)
      M_GameFatalError(E_uwGameMiniStructNull);

   switch(eObjectInit)
   {
    case OTI_ReinitTheMap:
     break;
    case OTI_MapLoaded:
     break;
  		case OTI_AlwaysCreated:
    case OTI_PlayerDead:
     break;
	default:
     break;
   }
}


/* 0x0043F890 */
void fn_vMicroCopyClone(struct tdstEngineObject_ * _p_stObjectDest,struct tdstEngineObject_ * _p_stObjectSrc)
{



   memcpy(_p_stObjectDest->h_Micro,_p_stObjectSrc->h_Micro,fn_ulMicroSizeOf());
}



ACP_tdxBool fn_bMicroGetActivationFlag(MS_tdxHandleToMicro h_Micro)
{
    return h_Micro->bIsActive;
}

/* 0x0043F8D0 */
void fn_vMicroSetActivationFlag(tdstEngineObject* hEngObj, struct tdstMicro_* h_MS_Micro, unsigned char _bActive)
{
    if (_bActive)
    {
        if (!h_MS_Micro->bIsActive)
        {
            fn_vAddMicro(hEngObj);
        }
    }
    else
    {
        if (h_MS_Micro->bIsActive)
        {
            fn_vDeleteMicro(hEngObj);
        }
    }

    h_MS_Micro->bIsActive = _bActive;
}

/* 0x0043F910 */
struct tdstEngineObject_ * fn_hReturnHandleMicroFromIndex(long lIndex)
{
   MIC_tdxHandleToMicro hMicro;
   int i;

   LST2_M_DynamicForEachElementOf(&(g_stIndexMicrosList.hMicrosList),hMicro,i)
   {
      if( ((tdstIndexMicros*)hMicro)->lIndex == lIndex )
         return( ((tdstIndexMicros*)hMicro)->hMicroObj );
   }
   return NULL;
}


/* 0x0043F930 */
void fn_vAddMicro(struct tdstEngineObject_* hEngObj)
{
    struct tdstIndexMicros_* hMicro;

    hMicro = (struct tdstIndexMicros_*)HMU_fn_p_vMalloc(sizeof(struct tdstIndexMicros_), 0);
    hMicro->hNextBrotherDyn = NULL; hMicro->hPrevBrotherDyn = NULL; hMicro->hFatherDyn = NULL;
    hMicro->lIndex = SND_fn_lCreateMicroSound();
    hMicro->hMicroObj = hEngObj;
    if (hMicro->hNextBrotherDyn != NULL) { hMicro->hNextBrotherDyn->hPrevBrotherDyn = hMicro->hPrevBrotherDyn; } if (hMicro->hPrevBrotherDyn != NULL) { hMicro->hPrevBrotherDyn->hNextBrotherDyn = hMicro->hNextBrotherDyn; } if (hMicro->hFatherDyn != NULL) { hMicro->hFatherDyn->lNumberOfElementsDyn--; if (hMicro->hFatherDyn->hFirstElementDyn == hMicro) { hMicro->hFatherDyn->hFirstElementDyn = hMicro->hNextBrotherDyn; } { struct tdstIndexMicros_** ppLast = &hMicro->hFatherDyn->hLastElementDyn; if (hMicro->hFatherDyn->hLastElementDyn == hMicro) { *ppLast = hMicro->hPrevBrotherDyn; } } } hMicro->hNextBrotherDyn = NULL; hMicro->hPrevBrotherDyn = NULL; hMicro->hFatherDyn = NULL; hMicro->hNextBrotherDyn = NULL; hMicro->hPrevBrotherDyn = g_stIndexMicrosList.hMicrosList.hLastElementDyn; hMicro->hFatherDyn = &g_stIndexMicrosList.hMicrosList; if (g_stIndexMicrosList.hMicrosList.hFirstElementDyn == NULL) { g_stIndexMicrosList.hMicrosList.hFirstElementDyn = hMicro; } else { g_stIndexMicrosList.hMicrosList.hLastElementDyn->hNextBrotherDyn = hMicro; } g_stIndexMicrosList.hMicrosList.hLastElementDyn = hMicro; g_stIndexMicrosList.hMicrosList.lNumberOfElementsDyn++;
    hEngObj->h_Micro->bIsActive = 1;
}


void fn_vDeleteMicro(tdstEngineObject* _hEngObj)
{
    MIC_tdxHandleToMicro hCurrentMicro;
    MIC_tdxHandleToMicro hMicro;
    int i;

    hMicro = NULL;
    LST2_M_DynamicForEachElementOf(&(g_stIndexMicrosList.hMicrosList), hCurrentMicro, i)
    {
        if (hCurrentMicro->hMicroObj == _hEngObj)
            hMicro = hCurrentMicro;
    }
    if (hMicro != NULL)
    {
        SND_fn_vDestroyMicroSound(hMicro->lIndex);
        LST2_M_DynamicIsolate(hMicro);
        _hEngObj->h_Micro->bIsActive = 0;
    }
}

/* 0x0043FA70 */
void fn_vRemoveAllMicros()
{
   MIC_tdxHandleToMicro hMicro,hNextElement;
   long lI;

   LST2_M_DynamicForEachMovingElementOf( &g_stIndexMicrosList.hMicrosList,hMicro,hNextElement,lI )
   {
      SND_fn_vDestroyMicroSound( hMicro->lIndex );
      LST2_M_DynamicIsolate( hMicro );

   }
   LST2_M_DynamicInitAnchor( &g_stIndexMicrosList.hMicrosList );
}



extern int fn_rGetMicroCoordinateX(int s32_ObjectId);
extern int fn_rGetMicroCoordinateY(int s32_ObjectId);
extern int fn_rGetMicroCoordinateZ(int s32_ObjectId);
extern int fn_rGetMicroVelocityX(int s32_ObjectId);
extern int fn_rGetMicroVelocityY(int s32_ObjectId);
extern int fn_rGetMicroVelocityZ(int s32_ObjectId);
extern int fn_rGetMicroNormalX(int s32_ObjectId);
extern int fn_rGetMicroNormalY(int s32_ObjectId);
extern int fn_rGetMicroNormalZ(int s32_ObjectId);
extern int fn_rGetMicroTangentX(int s32_ObjectId);
extern int fn_rGetMicroTangentY(int s32_ObjectId);
extern int fn_rGetMicroTangentZ(int s32_ObjectId);
extern int fn_bGetMicroPosition(int s32_ObjectId, _stVector *pst_Vector);
extern long RetMicroSonoreFILTRE(long lObj);


extern int fn_rGetMicroCoordinateX(int s32_ObjectId);
extern int fn_rGetMicroCoordinateY(int s32_ObjectId);
extern int fn_rGetMicroCoordinateZ(int s32_ObjectId);
extern int fn_rGetMicroVelocityX(int s32_ObjectId);
extern int fn_rGetMicroVelocityY(int s32_ObjectId);
extern int fn_rGetMicroVelocityZ(int s32_ObjectId);
extern int fn_rGetMicroNormalX(int s32_ObjectId);
extern int fn_rGetMicroNormalY(int s32_ObjectId);
extern int fn_rGetMicroNormalZ(int s32_ObjectId);
extern int fn_rGetMicroTangentX(int s32_ObjectId);
extern int fn_rGetMicroTangentY(int s32_ObjectId);
extern int fn_rGetMicroTangentZ(int s32_ObjectId);
extern int fn_bGetMicroPosition(int s32_ObjectId, _stVector *pst_Vector);
extern long RetMicroSonoreFILTRE(long lObj);
void __cdecl fn_vInitMicrosFunction(void)
{
   tdstAllRetMicroSound st_pfnRetMicroSound;

   memset(&st_pfnRetMicroSound,0,sizeof(st_pfnRetMicroSound));
   st_pfnRetMicroSound.X=(td_pfn_rRetSoundCoord)fn_rGetMicroCoordinateX;
   st_pfnRetMicroSound.Y=(td_pfn_rRetSoundCoord)fn_rGetMicroCoordinateY;
   st_pfnRetMicroSound.Z=(td_pfn_rRetSoundCoord)fn_rGetMicroCoordinateZ;
   st_pfnRetMicroSound.VX=(td_pfn_rRetSoundCoord)fn_rGetMicroVelocityX;
   st_pfnRetMicroSound.VY=(td_pfn_rRetSoundCoord)fn_rGetMicroVelocityY;
   st_pfnRetMicroSound.VZ=(td_pfn_rRetSoundCoord)fn_rGetMicroVelocityZ;
   st_pfnRetMicroSound.DNX=(td_pfn_rRetSoundCoord)fn_rGetMicroNormalX;
   st_pfnRetMicroSound.DNY=(td_pfn_rRetSoundCoord)fn_rGetMicroNormalY;
   st_pfnRetMicroSound.DNZ=(td_pfn_rRetSoundCoord)fn_rGetMicroNormalZ;
   st_pfnRetMicroSound.DTX=(td_pfn_rRetSoundCoord)fn_rGetMicroTangentX;
   st_pfnRetMicroSound.DTY=(td_pfn_rRetSoundCoord)fn_rGetMicroTangentY;
   st_pfnRetMicroSound.DTZ=(td_pfn_rRetSoundCoord)fn_rGetMicroTangentZ;
   st_pfnRetMicroSound.Filtre=(td_pfn_lRetSoundLong)RetMicroSonoreFILTRE;
   st_pfnRetMicroSound.pfnPosition=(td_pfn_bRetSoundVector)fn_bGetMicroPosition;
   st_pfnRetMicroSound.pfnVelocity=(td_pfn_bRetSoundVector)fn_bGetMicroVelocity;
   st_pfnRetMicroSound.pfnNormal=(td_pfn_bRetSoundVector)fn_bGetMicroNormal;
   st_pfnRetMicroSound.pfnTangent=(td_pfn_bRetSoundVector)fn_bGetMicroTangent;

   SND_fn_vSetRetMicroSound(&st_pfnRetMicroSound);
   LST2_M_DynamicInitAnchor(&g_stIndexMicrosList.hMicrosList);
}


int fn_bGetMicroPosition(int s32_ObjectId, _stVector *pst_Vector)
{
    tdstEngineObject *h_Micro;
    HIE_tdstSuperObject *h_SuperObj;
    MTH3D_tdstVector *p_stTranslation;
    MTH3D_tdstVector st_Vertex;
    int b_Answer;

    b_Answer = 0;
    if (pst_Vector != NULL)
    {
        h_Micro = fn_hReturnHandleMicroFromIndex(s32_ObjectId);
        if (h_Micro != NULL)
        {
            h_SuperObj = fn_h_StandardGameGetSuperObject(h_Micro->h_StandardGame);
            if (h_SuperObj != NULL)
            {
                p_stTranslation = (MTH3D_tdstVector *)&h_SuperObj->hGlobalMatrix->stTransformMatrix.stCol_3;
                MTH3D_M_vCopyVector(&st_Vertex, p_stTranslation);
                pst_Vector->f32x = st_Vertex.xX;
                pst_Vector->f32y = st_Vertex.xY;
                pst_Vector->f32z = st_Vertex.xZ;
                b_Answer = 1;
            }
        }
    }
    return b_Answer;
}


int fn_rGetMicroCoordinateX(int s32_ObjectId)
{
    _stVector st_Vector;
    int r_Answer;
    r_Answer = 0;
    if (fn_bGetMicroPosition(s32_ObjectId, &st_Vector)) {
        r_Answer = (int)(st_Vector.f32x * 65536.0f);
    }
    return r_Answer;
}


int fn_rGetMicroCoordinateY(int s32_ObjectId)
{
    _stVector st_Vector;
    int r_Answer;
    r_Answer = 0;
    if (fn_bGetMicroPosition(s32_ObjectId, &st_Vector)) {
        r_Answer = (int)(st_Vector.f32y * 65536.0f);
    }
    return r_Answer;
}


int fn_rGetMicroCoordinateZ(int s32_ObjectId)
{
    _stVector st_Vector;
    int r_Answer;
    r_Answer = 0;
    if (fn_bGetMicroPosition(s32_ObjectId, &st_Vector)) {
        r_Answer = (int)(st_Vector.f32z * 65536.0f);
    }
    return r_Answer;
}


int fn_bGetMicroVelocity(int s32_ObjectId, _stVector *pst_Vector)
{
    float xInvDTInSecond;
    MTH3D_tdstVector *p_stSpeed;
    MTH3D_tdstVector st_Velocity;
    struct DNM_stDynamics *p_stDynamics;
    MS_tdxHandleToDynam h_Dynam;
    tdstEngineObject *h_Micro;
    HIE_tdstSuperObject *h_SuperObj;
    int b_Answer;

    b_Answer = 0;
    if (pst_Vector != NULL)
    {
        h_Micro = fn_hReturnHandleMicroFromIndex(s32_ObjectId);
        if (h_Micro != NULL)
        {
            h_SuperObj = fn_h_StandardGameGetSuperObject(h_Micro->h_StandardGame);
            if (h_SuperObj != NULL)
            {
                h_Dynam = M_GetMSHandle(h_SuperObj, Dynam);
                if (h_Dynam != NULL)
                {
                    p_stDynamics = fn_p_stDynamGetDynamics(h_Dynam);
                    if (p_stDynamics != NULL)
                    {
                        if (DNM_M_lDynamicsGetObjectType(p_stDynamics) == 0)
                        {
                            p_stSpeed = DNM_M_p_stReportGetLastMove(p_stDynamics->m_tdstDynamicsBaseBlock.m_pstReport);
                            xInvDTInSecond = 1000.0f / (float)g_stEngineStructure.stEngineTimer.ulUsefulDeltaTime;
                            st_Velocity.xX = (float)(p_stSpeed->xX * (double)xInvDTInSecond);
st_Velocity.xY = (float)(p_stSpeed->xY * (double)xInvDTInSecond);
st_Velocity.xZ = (float)(p_stSpeed->xZ * (double)xInvDTInSecond);
                        }
                        else
                        {
                            st_Velocity.xX = p_stDynamics->m_tdstDynamicsBaseBlock.m_stPreviousSpeed.xX;
st_Velocity.xY = p_stDynamics->m_tdstDynamicsBaseBlock.m_stPreviousSpeed.xY;
st_Velocity.xZ = p_stDynamics->m_tdstDynamicsBaseBlock.m_stPreviousSpeed.xZ;
                        }
                        pst_Vector->f32x = st_Velocity.xX;
pst_Vector->f32y = st_Velocity.xY;
pst_Vector->f32z = st_Velocity.xZ;
                        b_Answer = 1;
                    }
                }
            }
        }
    }
    return b_Answer;
}

/* 0x0043FDB0 */
int fn_rGetMicroVelocityX(int s32_ObjectId)
{
    _stVector st_Vector;
    int r_Answer;
    r_Answer = 0;
    if (fn_bGetMicroVelocity(s32_ObjectId, &st_Vector)) {
        r_Answer = (int)(st_Vector.f32x * 65536.0f);
    }
    return r_Answer;
}

/* 0x0043FDF0 */
int fn_rGetMicroVelocityY(int s32_ObjectId)
{
    _stVector st_Vector;
    int r_Answer;
    r_Answer = 0;
    if (fn_bGetMicroVelocity(s32_ObjectId, &st_Vector)) {
        r_Answer = (int)(st_Vector.f32y * 65536.0f);
    }
    return r_Answer;
}

/* 0x0043FE30 */
int fn_rGetMicroVelocityZ(int s32_ObjectId)
{
    _stVector st_Vector;
    int r_Answer;
    r_Answer = 0;
    if (fn_bGetMicroVelocity(s32_ObjectId, &st_Vector)) {
        r_Answer = (int)(st_Vector.f32z * 65536.0f);
    }
    return r_Answer;
}

/* 0x0043FE70 */
int fn_bGetMicroNormal(int s32_ObjectId, _stVector* pst_Vector)
{
    MTH3D_tdstVector stV1, stV2, stV3;
    MTH3D_tdstVector stW1, stW2, stW3;
    MAT_tdstTransformation *pMatrix2;
    struct tdstMicro_ *h_MSMicro;
    struct tdstEngineObject_ *hEngObj;
    HIE_tdstSuperObject *h_SuperObj;
    int b_Answer = 0;

    if (pst_Vector != NULL)
    {
        hEngObj = fn_hReturnHandleMicroFromIndex(s32_ObjectId);
        if (hEngObj != NULL)
        {
            h_SuperObj = fn_h_StandardGameGetSuperObject(hEngObj->h_StandardGame);
            if (h_SuperObj != NULL)
            {
                h_MSMicro = M_GetMSHandle(h_SuperObj, Micro);
                if (h_MSMicro != NULL)
                {
                    pMatrix2 = h_MSMicro->hMicroMatrix;
                    MAT_fn_vGetRotationVectors(h_SuperObj->hGlobalMatrix, &stV1, &stV2, &stV3);
                    MAT_fn_vGetRotationVectors(pMatrix2, &stW1, &stW2, &stW3);
                    {
                        MTH3D_tdstVector stR;

                        stR.xX = MTH_M_xAdd(MTH_M_xAdd(MTH_M_xMul(stV1.xX, stW1.xX), MTH_M_xMul(stV2.xX, stW1.xY)), MTH_M_xMul(stV3.xX, stW1.xZ));
                        stR.xY = MTH_M_xAdd(MTH_M_xAdd(MTH_M_xMul(stV1.xY, stW1.xX), MTH_M_xMul(stV2.xY, stW1.xY)), MTH_M_xMul(stV3.xY, stW1.xZ));
                        stR.xZ = MTH_M_xAdd(MTH_M_xAdd(MTH_M_xMul(stV1.xZ, stW1.xX), MTH_M_xMul(stV2.xZ, stW1.xY)), MTH_M_xMul(stV3.xZ, stW1.xZ));
                        pst_Vector->f32x = stR.xX;
                        pst_Vector->f32y = stR.xY;
                        pst_Vector->f32z = stR.xZ;
                    }
                    b_Answer = 1;
                }
            }
        }
    }
    return b_Answer;
}

/* 0x0043FF70 */
int fn_rGetMicroNormalX(int s32_ObjectId)
{
    _stVector st_Vector;
    int r_Answer;
    r_Answer = 0;
    if (fn_bGetMicroNormal(s32_ObjectId, &st_Vector)) {
        r_Answer = (int)(st_Vector.f32x * 65536.0f);
    }
    return r_Answer;
}

/* 0x0043FFB0 */
int fn_rGetMicroNormalY(int s32_ObjectId)
{
    _stVector st_Vector;
    int r_Answer;
    r_Answer = 0;
    if (fn_bGetMicroNormal(s32_ObjectId, &st_Vector)) {
        r_Answer = (int)(st_Vector.f32y * 65536.0f);
    }
    return r_Answer;
}


int fn_rGetMicroNormalZ(int s32_ObjectId)
{
    _stVector st_Vector;
    int r_Answer;
    r_Answer = 0;
    if (fn_bGetMicroNormal(s32_ObjectId, &st_Vector)) {
        r_Answer = (int)(st_Vector.f32z * 65536.0f);
    }
    return r_Answer;
}

/* 0x00440030 */
int fn_bGetMicroTangent(int s32_ObjectId, _stVector* pst_Vector)
{
    MTH3D_tdstVector stV1, stV2, stV3;
    MTH3D_tdstVector stW1, stW2, stW3;
    MAT_tdstTransformation *pMatrix2;
    struct tdstMicro_ *h_MSMicro;
    struct tdstEngineObject_ *hEngObj;
    HIE_tdstSuperObject *h_SuperObj;
    int b_Answer = 0;

    if (pst_Vector != NULL)
    {
        hEngObj = fn_hReturnHandleMicroFromIndex(s32_ObjectId);
        if (hEngObj != NULL)
        {
            h_SuperObj = fn_h_StandardGameGetSuperObject(hEngObj->h_StandardGame);
            if (h_SuperObj != NULL)
            {
                h_MSMicro = M_GetMSHandle(h_SuperObj, Micro);
                if (h_MSMicro != NULL)
                {
                    pMatrix2 = h_MSMicro->hMicroMatrix;
                    MAT_fn_vGetRotationVectors(h_SuperObj->hGlobalMatrix, &stV1, &stV2, &stV3);
                    MAT_fn_vGetRotationVectors(pMatrix2, &stW1, &stW2, &stW3);
                    {
                        MTH3D_tdstVector stR;

                        stR.xX = MTH_M_xAdd(MTH_M_xAdd(MTH_M_xMul(stV1.xX, stW2.xX), MTH_M_xMul(stV2.xX, stW2.xY)), MTH_M_xMul(stV3.xX, stW2.xZ));
                        stR.xY = MTH_M_xAdd(MTH_M_xAdd(MTH_M_xMul(stV1.xY, stW2.xX), MTH_M_xMul(stV2.xY, stW2.xY)), MTH_M_xMul(stV3.xY, stW2.xZ));
                        stR.xZ = MTH_M_xAdd(MTH_M_xAdd(MTH_M_xMul(stV1.xZ, stW2.xX), MTH_M_xMul(stV2.xZ, stW2.xY)), MTH_M_xMul(stV3.xZ, stW2.xZ));
                        pst_Vector->f32x = stR.xX;
                        pst_Vector->f32y = stR.xY;
                        pst_Vector->f32z = stR.xZ;
                    }
                    b_Answer = 1;
                }
            }
        }
    }
    return b_Answer;
}

/* 0x00440130 */
int fn_rGetMicroTangentX(int s32_ObjectId)
{
    _stVector st_Vector;
    int r_Answer;
    r_Answer = 0;
    if (fn_bGetMicroTangent(s32_ObjectId, &st_Vector)) {
        r_Answer = (int)(st_Vector.f32x * 65536.0f);
    }
    return r_Answer;
}

/* 0x00440170 */
int fn_rGetMicroTangentY(int s32_ObjectId)
{
    _stVector st_Vector;
    int r_Answer;

    r_Answer = 0;
    if (fn_bGetMicroTangent(s32_ObjectId, &st_Vector)) {
        r_Answer = st_Vector.f32y * 65536.0f;
    }
    return r_Answer;
}

/* 0x004401B0 */
int fn_rGetMicroTangentZ(int s32_ObjectId)
{
    _stVector st_Vector;
    int r_Answer;

    r_Answer = 0;
    if (fn_bGetMicroTangent(s32_ObjectId, &st_Vector)) {
        r_Answer = (int)(st_Vector.f32z * 65536.0f);
    }
    return r_Answer;
}

/* 0x004401F0 */
void GAM_fn_vChangeCharacterForMicro(HIE_tdstSuperObject* _hCharacter)
{
    g_stIndexMicrosList.hMicrosList.hFirstElementDyn->hMicroObj = _hCharacter->hLinkedObject.p_stCharacter;
}


long RetMicroSonoreFILTRE(long lObj)
{
    return 0;
}
