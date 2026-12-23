




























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
	POS_fn_vSetRotationMatrix(((MS_tdxHandleToMicro)p_stObject->h_Micro)->hMicroMatrix, &stI, &stJ, &stK);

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


void GAM_fn_vChangeCharacterForMicro(HIE_tdstSuperObject* _hCharacter)
{
    g_stIndexMicrosList.hMicrosList.hFirstElementDyn->hMicroObj = _hCharacter->hLinkedObject.p_stCharacter;
}
