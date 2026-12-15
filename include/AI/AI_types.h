#pragma once

#include <stddef.h>
#include "ACP/ACP_types.h"
#include "MTH/MTH3D.h"
#include "HIE/HIE_types.h"
#include "AI/AI_globals.h"

struct tdstActionTableEntry_;
struct tdstActionTable_;

extern unsigned char g_ucUseDefaultActionReturn;
extern unsigned char g_ucNewActionReturn;

struct tdstActionTableEntry_ *__cdecl fn_p_stSimulateAllocActionTableEntry(
    char **p_ptr, unsigned char ucActionTableNbEntry);

struct tdstActionTable_ *__cdecl fn_p_stSimulateAllocActionTable(
    char **p_ptr, unsigned char ucActionTableNbEntry);

struct AI_tdstAIModel_;
struct AI_tdstIntelligence_;
struct AI_tdstDsgMem_;

#include "AI/AI_Handl.h"
#include "AI/AI_Struc.h"

struct AI_tdstDsgVar_;
typedef struct AI_tdstDsgVar_    AI_tdstDsgVar;

typedef struct AI_tdstScriptAI_
{
    void          *p_stComport;
    unsigned long  ulNbComport;
    unsigned long  ulNoComportInitDefault;
    unsigned char  ucActionTableNbEntry;
} AI_tdstScriptAI;

typedef struct AI_tdstDsgMem_
{
    AI_tdstDsgVar **p_p_stDsgVar;
    char           *p_cDsgMemBufferInit;
    char           *p_cDsgMemBuffer;
} AI_tdstDsgMem;

typedef struct AI_tdstIntelligence_
{
    AI_tdstScriptAI **p_p_stScriptAI;
    void             *p_stCurrentSchedule;
    void             *p_stCurrentComport;
    void             *p_stPrevComport;
    struct tdstActionTable_ *p_stActionTable;
    unsigned long     ulNoComportInit;
} AI_tdstIntelligence;

#include "AI/AI_Erm.h"

#include "MMG/CpaMmg.h"

#define AI_M_ChooseMemoryBlock() \
    Mmg_fn_v_SetModeAlloc(g_ucAIModuleId, AI_g_ucMemoryBlockUsed, C_ucMmgDefaultChannel)

char  *__cdecl fn_p_cSimulateAllocDsgMemBuffer(char **p_ptr,
                                                  unsigned long ulSize);
AI_tdstDsgMem *__cdecl fn_p_stSimulateAllocDsgMem(
    char **p_ptr, AI_tdstDsgVar **p_p_stDsgVar, unsigned long ulSize);
AI_tdstIntelligence *__cdecl fn_p_stSimulateAllocIntelligence(
    char **p_ptr, AI_tdstScriptAI **p_p_stScriptAI,
    unsigned char ucActionTableNbEntry);

#include "AI/GSParam.h"

#include "AI/StrIntel.h"

tdstNodeInterpret *__cdecl fn_p_stSkipThisArgument(tdstNodeInterpret *p_stTree);

char *__cdecl fn_szGetStringFromTextOrStringParam(AI_tdstGetSetParam *p_stValue);

#include "AI/TypePtr.h"

#include "AI/ConvKey.h"
#include "AI/ConvCond.h"

#include "AI/ConvFunc.h"
#include "AI/ConvOper.h"

tdstNodeInterpret *__cdecl fn_p_stEvalKeyWord(
    HIE_tdstSuperObject *p_SuperObjPerso,
    tdstNodeInterpret *p_stTree,
    AI_tdstGetSetParam *p_stValue);

tdstNodeInterpret *__cdecl fn_p_stEvalCondition(
    HIE_tdstSuperObject *p_SuperObjPerso,
    tdstNodeInterpret *p_stTree,
    AI_tdstGetSetParam *p_stValue);

tdstNodeInterpret *__cdecl fn_p_stEvalTree(
    HIE_tdstSuperObject *p_SuperObjPerso,
    tdstNodeInterpret *p_stTree,
    AI_tdstGetSetParam *p_stValue);

tdstNodeInterpret *__cdecl fn_p_stEvalFunction(
    HIE_tdstSuperObject *p_SuperObjPerso,
    tdstNodeInterpret *p_stTree,
    AI_tdstGetSetParam *p_stValue);

tdstNodeInterpret *__cdecl fn_p_stEvalOperator(
    HIE_tdstSuperObject *p_SuperObjPerso,
    tdstNodeInterpret *p_stTree,
    AI_tdstGetSetParam *p_stValue);

tdstNodeInterpret *__cdecl fn_p_stEvalProcedure(
    HIE_tdstSuperObject *p_SuperObjPerso,
    tdstNodeInterpret *p_stTree,
    AI_tdstGetSetParam *p_stValue);

tdstNodeInterpret *__cdecl fn_p_stEvalEndOfTree(
    HIE_tdstSuperObject *p_SuperObjPerso,
    tdstNodeInterpret *p_stTree,
    AI_tdstGetSetParam *p_stValue);

tdstNodeInterpret *__cdecl fn_p_stEvalBeginMacro(
    HIE_tdstSuperObject *p_SuperObjPerso,
    tdstNodeInterpret *p_stTree,
    AI_tdstGetSetParam *p_stValue);

tdstNodeInterpret *__cdecl fn_p_stEvalConstant(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue);
tdstNodeInterpret *__cdecl fn_p_stEvalReal(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue);
tdstNodeInterpret *__cdecl fn_p_stEvalButton(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue);
tdstNodeInterpret *__cdecl fn_p_stEvalColor(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue);
tdstNodeInterpret *__cdecl fn_p_stEvalPersoRef(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue);
tdstNodeInterpret *__cdecl fn_p_stEvalActionRef(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue);
tdstNodeInterpret *__cdecl fn_p_stEvalSuperObjectRef(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue);
tdstNodeInterpret *__cdecl fn_p_stEvalObjectTableRef(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue);
tdstNodeInterpret *__cdecl fn_p_stEvalModelRef(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue);
tdstNodeInterpret *__cdecl fn_p_stEvalWayPointRef(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue);
tdstNodeInterpret *__cdecl fn_p_stEvalModuleRef(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue);
tdstNodeInterpret *__cdecl fn_p_stEvalString(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue);
tdstNodeInterpret *__cdecl fn_p_stEvalFamilyRef(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue);
tdstNodeInterpret *__cdecl fn_p_stEvalComportRef(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue);
tdstNodeInterpret *__cdecl fn_p_stEvalTextRef(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue);
tdstNodeInterpret *__cdecl fn_p_stEvalGameMaterialRef(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue);
tdstNodeInterpret *__cdecl fn_p_stEvalDsgVarId(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue);
tdstNodeInterpret *__cdecl fn_p_stEvalLipsSynchroRef(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue);
tdstNodeInterpret *__cdecl fn_p_stEvalSoundEventRef(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue);
tdstNodeInterpret *__cdecl fn_p_stEvalParticleGenerator(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue);
tdstNodeInterpret *__cdecl fn_p_stEvalLight(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue);
tdstNodeInterpret *__cdecl fn_p_stEvalCaps(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue);
tdstNodeInterpret *__cdecl fn_p_stEvalGraph(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue);
tdstNodeInterpret *__cdecl fn_p_stEvalMask(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue);
tdstNodeInterpret *__cdecl fn_p_stEvalConstantVector(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue);

#define AI_C_INVALID_GET                ((unsigned char)0)

tdstNodeInterpret *__cdecl fn_p_stEvalField(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue);

tdstNodeInterpret *__cdecl fn_p_stEvalDsgVarRef(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue);

tdstNodeInterpret *__cdecl fn_p_stEvalVector(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue);

#define AI_M_eMetaActionIdInterpret(p_Tree)  ((p_Tree)->uId.eMetaActionId)
#define AI_M_NodeToSkip(p_Tree)              ((p_Tree)->uwNodeToSkip)

tdstNodeInterpret *__cdecl fn_p_stSwapNextParameter(tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl fn_p_stEvalMetaAction(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue);

#define AI_M_GetMacroInitTree(p_stMacro)    ((p_stMacro)->p_stInitTree)
#define AI_M_GetMacroCurrentTree(p_stMacro) ((p_stMacro)->p_stCurrentTree)
#define AI_E_ti_MacroRef                    ((unsigned char)39)

tdstNodeInterpret *__cdecl fn_p_stEvalMacro(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue);

tdstNodeInterpret *__cdecl fn_p_stSkipThenElseParameter(
    tdstNodeInterpret *p_stTree, tdstNodeInterpret *p_stTreeInit);

tdstNodeInterpret *__cdecl fn_p_stGetPersoAbsolutePosition(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue);

tdstNodeInterpret *__cdecl fn_p_stGetMyAbsolutePosition(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue);

tdstNodeInterpret *__cdecl fn_p_stDistanceToPerso(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue);

tdstNodeInterpret *__cdecl fn_p_stDistanceFunction(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue);

tdstNodeInterpret *__cdecl fn_p_stMathTernarReal(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue);

tdstNodeInterpret *__cdecl fn_p_stDistanceToPersoCenter(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue);

tdstNodeInterpret *__cdecl fn_p_stLocalToGlobal(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue);
tdstNodeInterpret *__cdecl fn_p_stGlobalToLocal(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue);

tdstNodeInterpret *__cdecl fn_p_stHitPointsAndHitPointsMaxFunction(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue);

tdstNodeInterpret *__cdecl fn_p_stListFunction(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue);

tdstNodeInterpret *__cdecl fn_p_stTimeFunction(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue);

tdstNodeInterpret *__cdecl fn_p_stInputFunction(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue);

tdstNodeInterpret *__cdecl fn_p_stGetWpAbsolutePosition(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue);

tdstNodeInterpret *__cdecl fn_p_stMathAbsoluteValue(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue);

tdstNodeInterpret *__cdecl fn_p_stRealFunction(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue);

tdstNodeInterpret *__cdecl MGT_fn_p_stGetInfo(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue);

tdstNodeInterpret *__cdecl fn_p_stGetFrameLength(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue);

tdstNodeInterpret *__cdecl fn_p_stGetDTFunction(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue);

tdstNodeInterpret *__cdecl fn_p_stCode4VitessePadAnalogique(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue);

tdstNodeInterpret *__cdecl fn_p_stMiscFunction(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue);

tdstNodeInterpret *__cdecl fn_p_stSaveGameFunction(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue);

tdstNodeInterpret *__cdecl fn_p_stIsAValidSlotName(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue);

tdstNodeInterpret *__cdecl fn_p_stCode4PointsDeMagie(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue);

tdstNodeInterpret *__cdecl fn_p_stCode4PointsDair(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue);

tdstNodeInterpret *__cdecl fn_p_stGetNearestActorInCurrentSector(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue);

tdstNodeInterpret *__cdecl fn_p_stGetNbActivePerso(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue);

tdstNodeInterpret *__cdecl fn_p_stGetSituationOnRail(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue);

tdstNodeInterpret *__cdecl fn_p_stPersoCapabilityFunction(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue);

tdstNodeInterpret *__cdecl fn_p_stCapabilityFunction(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue);

tdstNodeInterpret *__cdecl fn_p_stGetNbFrame(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue);

tdstNodeInterpret *__cdecl fn_p_stDotProduct(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue);

tdstNodeInterpret *__cdecl fn_p_stVectorOperations(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue);

tdstNodeInterpret *__cdecl fn_p_stGetSPOCoordinates(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue);

tdstNodeInterpret *__cdecl fn_p_stTractionFactorFunction(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue);

tdstNodeInterpret *__cdecl fn_p_stGetCPUCounter(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue);

tdstNodeInterpret *__cdecl fn_p_stGraphFunction(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue);

tdstNodeInterpret *__cdecl fn_p_stGraphToWayFunction(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue);

tdstNodeInterpret *__cdecl fn_p_stWayFunction(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue);

tdstNodeInterpret *__cdecl fn_p_stCloserWPInGraph(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue);

tdstNodeInterpret *__cdecl fn_p_stTravelOnAGraph(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue);

tdstNodeInterpret *__cdecl fn_p_stMiscFuncOnTypeOfWP(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue);

tdstNodeInterpret *__cdecl fn_p_stGetScrollSpeed(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue);

tdstNodeInterpret *__cdecl fn_p_stGetZDxCenter(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue);

tdstNodeInterpret *__cdecl fn_p_stCode4PersoLePlusProche(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue);

tdstNodeInterpret *__cdecl fn_p_stCode4TextAffiche(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue);

tdstNodeInterpret *__cdecl fn_p_stGetCollisionWithCollideMaterial(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue);

tdstNodeInterpret *__cdecl fn_p_stGetNormalCollideVector(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue);

tdstNodeInterpret *__cdecl fn_p_GetMechanicParameter(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue);

tdstNodeInterpret *__cdecl fn_p_stGetCollidePoint(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue);

tdstNodeInterpret *__cdecl fn_p_stCode4VitesseHorizontaleDuPerso(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue);

tdstNodeInterpret *__cdecl fn_p_GetHierarchyLink(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue);

tdstNodeInterpret *__cdecl fn_p_ComputeJumpImpulsion(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue);

tdstNodeInterpret *__cdecl fn_p_GetBooleanInArray(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue);

tdstNodeInterpret *__cdecl fn_p_stGetPersoSighting(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue);

tdstNodeInterpret *__cdecl fn_p_st3DFunc(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue);

tdstNodeInterpret *__cdecl fn_p_stGetButtonName(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue);

tdstNodeInterpret *__cdecl CAM_fn_p_stGetVectorParameter(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue);

tdstNodeInterpret *__cdecl CAM_fn_p_stGetRealParameter(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue);

tdstNodeInterpret *__cdecl CAM_fn_p_stGetTargetedSuperObject(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue);

tdstNodeInterpret *__cdecl CAM_fn_p_stGetTypeOfViewport(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue);

tdstNodeInterpret *__cdecl CAM_fn_p_stGetCameraOfViewport(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue);

tdstNodeInterpret *__cdecl CAM_fn_p_stGetSectorCameraType(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue);

tdstNodeInterpret *__cdecl CAM_fn_p_stComputeCurrentTarget(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue);

tdstNodeInterpret *__cdecl CAM_fn_p_stComputeTargetWithTgtPerso(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue);

tdstNodeInterpret *__cdecl CAM_fn_p_stGetBestPos(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue);

tdstNodeInterpret *__cdecl fn_p_stGetNbAvailableResolution(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue);

tdstNodeInterpret *__cdecl fn_p_stGetCurrentResolution(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue);

tdstNodeInterpret *__cdecl fn_p_stGetNameResolution(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue);

tdstNodeInterpret *__cdecl fn_p_stGetNbSlotsAvailable(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue);

tdstNodeInterpret *__cdecl fn_p_stGetVideoOptions(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue);

tdstNodeInterpret *__cdecl fn_p_stGetBrightness(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue);

tdstNodeInterpret *__cdecl AI_PC_fn_p_stSaveVideoMode(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue);

tdstNodeInterpret *__cdecl AI_PC_fn_p_stIsResolutionAvailable(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue);

tdstNodeInterpret *__cdecl fn_p_stGetLastCollisionActor(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue);

tdstNodeInterpret *__cdecl fn_p_stVectorAndAngle(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue);

tdstNodeInterpret *__cdecl fn_p_stCode4LitCentreZDx(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue);

tdstNodeInterpret *__cdecl fn_p_stCode4LitPositionZDx(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue);

tdstNodeInterpret *__cdecl fn_p_stCode4LitDimensionZDx(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue);

tdstNodeInterpret *__cdecl fn_p_stCode4LitAxeZDx(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue);

tdstNodeInterpret *__cdecl fn_p_stComputeRebondVector(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue);

tdstNodeInterpret *__cdecl fn_p_stCode4VecteurPointAxe(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue);

tdstNodeInterpret *__cdecl fn_p_stGetCollision(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue);

tdstNodeInterpret *__cdecl fn_p_stCollideCommunicationFunc(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue);

tdstNodeInterpret *__cdecl fn_p_GetPriviligedActivationZdx(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue);

tdstNodeInterpret *__cdecl fn_p_GetComputationFrequency(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue);

tdstNodeInterpret *__cdecl fn_p_stGetDriversAvailable(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue);
tdstNodeInterpret *__cdecl fn_p_stGetCurrentLanguageId(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue);
tdstNodeInterpret *__cdecl fn_p_stGetNbLanguages(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue);
tdstNodeInterpret *__cdecl fn_p_stGetLanguageText(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue);
tdstNodeInterpret *__cdecl fn_p_stTextToInt(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue);

tdstNodeInterpret *__cdecl fn_p_stOptionRecupererFunc(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue);

tdstNodeInterpret *__cdecl fn_p_stOptionSlotIsValid(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue);

tdstNodeInterpret *__cdecl fn_p_stGetMSSoundValues(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue);

tdstNodeInterpret *__cdecl fn_p_stGetStdGameLimit(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue);

tdstNodeInterpret *__cdecl fn_p_stVectorFunction(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue);

tdstNodeInterpret *__cdecl fn_p_stComputeProtectKey(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue);

tdstNodeInterpret *__cdecl fn_p_stComputeXor(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue);

tdstNodeInterpret *__cdecl AI_PC_fn_p_stComputeNotU(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue);

tdstNodeInterpret *__cdecl fn_p_stGameMaterialFunction(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue);

tdstNodeInterpret *__cdecl fn_p_stColorFunction(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue);

tdstNodeInterpret *__cdecl fn_p_stVisualGameMaterialFunction(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue);

tdstNodeInterpret *__cdecl fn_p_st_SPO_GetDrawFlag(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue);

tdstNodeInterpret *__cdecl fn_p_stHitPointsProcedure(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl fn_p_stHitPointsMaxProcedure(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl fn_p_st_ACT_SetDrawFlag(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl fn_p_stListZDDZDEProcedure(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl fn_p_stListProcedure(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl fn_p_stListEnsembleProcedure(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl fn_p_stFogProcedure(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl MGT_fn_p_stActiveMagnet(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl MGT_fn_p_stDeactiveMagnet(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl MGT_fn_p_stSetParam(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl fn_p_st_FootPath_AddFootPrint(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl fn_p_st_FootPath_Clear(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl fn_p_st_SinusEffect_SetFreq(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl fn_p_st_SinusEffect_SetAmplitude(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl fn_p_st_SinusEffect_SetState(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl fn_p_st_SinusEffect_SetRLIParams(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl fn_p_st_SPO_SetDrawFlag(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl fn_p_st_SPO_SetEngineDisplayModeFlag(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl fn_p_stKeyboardProcedure(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl fn_p_stNoneProcedure(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl fn_p_stChangeComportIntelligenceProcedure(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl fn_p_stChangeComportReflexProcedure(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl fn_p_stChangeMyComportIntelligenceProcedure(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl fn_p_stChangeMyComportReflexProcedure(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl fn_p_stChangeMyComportIntelligenceAndReflexProcedure(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl fn_p_stChangeActionProcedure(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl fn_p_stChangeActionRandomProcedure(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl fn_p_stLoopKeyWord(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl fn_p_stEndLoopKeyWord(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl fn_p_stBreakKeyword(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl fn_p_stMiscNoProcedure(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl fn_p_stMiscProcedure(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl fn_p_stMiscUltraProcedure(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl fn_p_stMiscMoreProcedure(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl fn_p_stLinkTableProcedure(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl fn_p_stBuildObjectTableFromTableAndStringProcedure(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl fn_p_stModuleControlProcedure(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl fn_p_stSaveGameProcedure(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl fn_p_stChangeActivationChannelProcedure(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl fn_p_stPersoLightProcedure(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl fn_p_stSoundProcedure(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl fn_p_stParticleGeneratorProcedure(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl fn_p_stTransparenceProcedure(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl fn_p_stDisplayProcedure(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl fn_p_stMenuAndVignetteProcedure(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl fn_p_stTurnProcedure(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl fn_p_stTurnPersoProcedure(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl fn_p_stKillPersoAndClearVariableProcedure(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl fn_p_stVisualGameMaterialProcedure(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl fn_p_stAGOProcedure(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl fn_p_stOptionChangerProc(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl fn_p_stDynamProcedure(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl fn_p_stCustomBitsProc(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl fn_p_st3DProc(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl fn_p_stFixePositionPerso(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl fn_p_stCode4MagicPointsProcedures(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl fn_p_stCode4AirPointsProcedures(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl fn_p_stSetLocalLight(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl fn_p_stSetLight(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl fn_p_stRLIProcedure(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl fn_p_stReinitGraphProcedure(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl fn_p_stSetScrollSpeed(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl fn_p_stManageFrame(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl fn_p_stFreezeAnim(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl fn_p_stSetSPOCoordinates(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl fn_p_stSPOSuperimpoed(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl fn_p_stFixePositionFade(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl fn_p_stSetZDxSize(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl fn_p_stSortArray(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl CAM_fn_p_stForceMovingOnRail(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl fn_p_stActiveJoystickAnal(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl fn_p_stPauseSound(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl fn_p_stSetSoundVolume(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl fn_p_stInitKeyBoardDirections(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl fn_p_stJFFTXTProcedure(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl fn_p_stInGameMenuProcedure(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl AI_fn_p_stSetPcEngineFlags(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl fn_p_stTractionFactorProcedure(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl fn_p_stCapabilityProcedure(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl fn_p_stSetTooFarLimit(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl fn_p_stSetTransparencyZone(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl fn_p_stBaseFrequenceForMenu(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl fn_p_stSaveSinusEffectContext(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl fn_p_stSetDopplerEffect(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl fn_p_st3DProc_ForReorientation(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl fn_p_stChangePersoHorizSighting(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl fn_p_SetMechanicSpeedVector(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl fn_p_SetMechanicSpeedReal(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl fn_p_stCollideCommunicationProc(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl fn_p_stResetLastCollisionActor(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl fn_p_stStringProc(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl fn_p_stIntToText(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl fn_p_SetMechanicOption(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl fn_p_SetMechanicRealParameter(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl fn_p_SetMechanic3RealParameter(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl fn_p_SetMechanicVectorParameter(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl fn_p_SetMechanicListParameter(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl fn_p_PlatformLink(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl fn_p_HierFatherLink(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl fn_p_LinkControl(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl fn_p_stFixePositionZDx(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl fn_p_stChangeLigthIntensity(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl fn_SPO_p_stChangeFlag(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl fn_p_stChangeActorSpoFlag(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl fn_p_stChangeScreen(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl fn_p_stShadow(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl fn_p_stSetPrivilegeActivationZDx(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl fn_p_stActivationZDR(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl fn_p_stSetCollSetCollisionFlag(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl fn_p_stSetComputationFrequency(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl fn_p_stWorldMapProc(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl CAM_fn_p_stSetIAFlags(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl CAM_fn_p_stSetDNMFlags(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl CAM_fn_p_stActivate(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl CAM_fn_p_stChangeChannel(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl CAM_fn_p_stChangeTgtPerso(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl CAM_fn_p_stChangeSecondTgtPerso(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl CAM_fn_p_stAssociateViewport(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl CAM_fn_p_stChangeRealParameter(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl CAM_fn_p_stChangeVectorParameter(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl CAM_fn_p_stChangeConstants(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl CAM_fn_p_stReset(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl CAM_fn_p_stSetForce(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl CAM_fn_p_stConstants(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl CAM_fn_p_stForceBestPos(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl CAM_fn_p_stForceNormalState(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl CAM_fn_p_stCameraMode(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl fn_p_stSetCenterPosition(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl fn_p_stSetMaximalValues(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl fn_p_stTextSuperImposed(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl fn_p_stCode4ChangeCaractere(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl fn_p_stCode4FormateTexte(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl fn_p_stMiscProcOnTypeOfWP(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl fn_p_stTurnToPosition(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl CAM_fn_p_stUpdatePosition(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl fn_p_stSetAnalogJoystickAxes(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl fn_p_stReadAnalogJoystickMario(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl fn_p_stSetBooleanInArray(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl fn_p_stSetDefaultFormatCharacter(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl fn_p_stSelectDriver(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl fn_p_stSelectResolution(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl fn_p_stChangeBrightness(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl fn_p_stTextIntegerParameter(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl fn_p_stTextRealParameter(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl fn_p_stSetInStereoMode(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl fn_p_stSetaturationAndBackgroundDistance(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl fn_p_stSaveCurrentSoundRequest(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl AI_fn_p_stPcSetSoundGlobal(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl fn_p_SetMechanic3Real(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl fn_p_SetMechanicClimbSpeedLimit(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl fn_p_stPrepareMorph(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);
tdstNodeInterpret *__cdecl fn_p_stStopMorph(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);
tdstNodeInterpret *__cdecl fn_p_stMorphing(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl fn_p_stMathFunctionInt(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue);

tdstNodeInterpret *__cdecl fn_p_stMathFunctionReal(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue);

typedef struct AI_tdstTreeInterpret_
{
    tdstNodeInterpret *p_stNodeInterpret;

} AI_tdstTreeInterpret;

typedef struct AI_tdstMacro_
{
    AI_tdstTreeInterpret *p_stInitTree;
    AI_tdstTreeInterpret *p_stCurrentTree;
} AI_tdstMacro;

typedef struct AI_tdstComport_
{
    AI_tdstTreeInterpret *p_stRules;
    AI_tdstTreeInterpret *p_stSchedule;
    unsigned char         ucNbRules;
} AI_tdstComport;

#define AI_M_GetComportSchedule(p_stComp)     ((p_stComp)->p_stSchedule)
#define AI_M_GetTreeComportSchedule(p_stComp) (AI_M_GetComportSchedule(p_stComp)->p_stNodeInterpret)
#define AI_M_GetCurrentComport(p_stInt)       ((p_stInt)->p_stCurrentComport)
#define AI_M_GetPrevComport(p_stInt)          ((p_stInt)->p_stPrevComport)
#define AI_M_GetCurrentSchedule(p_stInt)      ((p_stInt)->p_stCurrentSchedule)

#define AI_M_GetComportRules(p_stComp)        (((AI_tdstComport *)(p_stComp))->p_stRules)
#define AI_M_GetComportNbRules(p_stComp)      (((AI_tdstComport *)(p_stComp))->ucNbRules)
#define AI_M_GetRules(p_stInt)                (AI_M_GetComportRules(AI_M_GetCurrentComport(p_stInt)))
#define AI_M_GetRuleN(p_stInt, NRule)         (&(AI_M_GetRules(p_stInt)[(NRule)]))
#define AI_M_GetNbRules(p_stInt)              (AI_M_GetComportNbRules(AI_M_GetCurrentComport(p_stInt)))
#define AI_M_GetNodeInterpret(p_Tree)         ((p_Tree)->p_stNodeInterpret)
#define AI_M_GetNodeInterpretN(p_Tree, NNode) (&(AI_M_GetNodeInterpret(p_Tree)[NNode]))

void __cdecl fn_vInitActionTableEntry(AI_tdstIntelligence *p_stIntelligence, unsigned char ucNEntry,
                                      unsigned char ucNumRule, tdstNodeInterpret *p_stNode, unsigned char bfUsed);
void __cdecl fn_vUnuseCurrentActionTableEntry(AI_tdstIntelligence *p_stIntelligence);
void __cdecl fn_vUnuseAllRulesWhichHaveGreaterNumRule(AI_tdstIntelligence *p_stIntelligence, unsigned char ucNumRule);
void __cdecl fn_vUnuseAllRulesFromSchedule(AI_tdstIntelligence *p_stIntelligence);

unsigned char __cdecl fn_ucIsRuleInActionTable(AI_tdstIntelligence *p_stIntelligence, unsigned char ucNumRule);
tdstNodeInterpret *__cdecl fn_p_stGetTableAction(AI_tdstIntelligence *p_stIntelligence, unsigned char ucNEntry);

unsigned char __cdecl fn_ucIntelligenceRulesEngine(HIE_tdstSuperObject *p_SuperObjPerso, AI_tdstIntelligence *p_stIntelligence);
unsigned char __cdecl fn_ucIntelligenceScheduleEngine(HIE_tdstSuperObject *p_SuperObjPerso, AI_tdstIntelligence *p_stIntelligence);
void          __cdecl fn_vComputeScheduleInterrupt(AI_tdstIntelligence *p_stIntelligence);

tdstNodeInterpret *__cdecl fn_p_stIntelligenceEvalTreeEngine(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue);

unsigned char __cdecl fn_ucGetActionReturn(AI_tdstGetSetParam *p_stValue, tdstNodeInterpret *p_stTree, unsigned char ucDepth);
unsigned char __cdecl fn_ucIsThereAnotherCommand(tdstNodeInterpret *p_stTree, unsigned char ucDepth);

#include "AI/ConvProc.h"

extern HIE_tdstSuperObject *g_hCurrentSuperObjPerso;

void __cdecl fn_vGetUltraOperatorPerso(
    unsigned char        bYouHaveRightToUseThisFunction,
    HIE_tdstSuperObject *hCurrentSuperObjPerso,
    HIE_tdstSuperObject **hNewSuperObjPerso);

unsigned char __cdecl fn_ucChangeComportIntell(
    AI_tdstIntelligence *p_stIntelligence,
    AI_tdstComport      *p_stComport);

#include "GAM/Actions/Brain.h"

ACP_tdxBool __cdecl fn_bIntelligenceEngine(HIE_tdstSuperObject *p_SuperObjPerso,
                                           AI_tdstIntelligence *p_stIntelligence);

struct tdstNodeInterpret_ *__cdecl fn_p_stOperatorGetPerso(
    HIE_tdstSuperObject *p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree,
    HIE_tdstSuperObject **hSuperObjPersoFound);
void __cdecl fn_vSetUltraOperatorPerso(HIE_tdstSuperObject *hCurrentSuperObjPerso,
                                       HIE_tdstSuperObject *hNewCurrentSuperObjPerso);

extern unsigned long AI_g_ulSpoMask;
extern unsigned long AI_g_ulOverRideRayTraceSpoMask;

extern MTH3D_tdstVector       AI_g_stCollideParameterPoint;
extern MTH3D_tdstVector       AI_g_stCollideParameterVector;
extern MTH3D_tdstVector       AI_g_stCollideResultPoint;
extern MTH3D_tdstVector       AI_g_stCollideResultVector;
extern HIE_tdstSuperObject   *AI_g_hSuperObjectHit;
extern unsigned long AI_g_ulMode;

#define AI_C_HIE_C_ulActor          ((unsigned long)2)
#define AI_C_SECT_ModeLookOnly      ((char)0x02)

typedef HIE_tdstSuperObject *(__cdecl *AI_tdp_SCT_fn_hResearchInWhatSectorIAm)(
    HIE_tdstSuperObject *, MTH3D_tdstVector *);
typedef unsigned char (__cdecl *AI_tdp_HIE_bIntersectSegmentWithFirstSuperObject)(
    MTH3D_tdstVector *, MTH3D_tdstVector *, void *,
    MTH3D_tdstVector *, MTH3D_tdstVector *, HIE_tdstSuperObject **);
typedef unsigned char (__cdecl *AI_tdp_SECT_fn_bIsThisSectorVirtual)(HIE_tdstSuperObject *);
typedef void (__cdecl *AI_tdp_SECT_fn_vGetMinPointInBorder)(void *, MTH3D_tdstVector *);
typedef void (__cdecl *AI_tdp_SECT_fn_vGetMaxPointInBorder)(void *, MTH3D_tdstVector *);
typedef unsigned char (__cdecl *AI_tdp_INT_fn_bDetectIntersectSegmentWithBox)(
    MTH3D_tdstVector *, MTH3D_tdstVector *,
    MTH3D_tdstVector *, MTH3D_tdstVector *, MTH3D_tdstVector *);
typedef unsigned long (__cdecl *AI_tdp_fn_ulStandardGameGetCustomBitsSO)(HIE_tdstSuperObject *);

void __cdecl fn_vComputeCollideResult(HIE_tdstSuperObject *hSender);

#define AI_eFunc_GetSlotDate          0xD7
#define AI_eFunc_GetSlotName          0xD8
#define AI_eFunc_GetSlotScore         0xD9
#define AI_eFunc_GetStringCharAt      0xDA
#define AI_eFunc_GetFormattedTextInfo 0xDB
#define AI_eFunc_GetInputEntryName    0xDC

#include "AI/Intell.h"

#define E_uwAIFatalNotValidFunction ((unsigned short)0x27)

#include "AI/AIMacros.h"

long  __cdecl GAM_PC_fn_lGetSaveSlotId(long lSlotId);
char *__cdecl GAM_PC_fn_p_szGetSaveSlotNameScore(long lSlotId);
char *__cdecl GAM_PC_fn_szFormatSaveSlotDate(long lSlotId);
int   __cdecl GAM_PC_fn_lEnsureDefaultSaveSlot(void);

void __cdecl fn_vMSLightSetOnOff(void *h_MSLight, unsigned char bOnOff);
void __cdecl fn_vMSLightSetTypeOfLight(void *h_MSLight, long lTypeOfLight);
void __cdecl fn_vMSLightSetColorRGBA(void *h_MSLight, float xR, float xG, float xB, float xA);
void __cdecl fn_vMSLightSetNearFar(void *h_MSLight, float xNear, float xFar);
void __cdecl fn_vMSLightSetLittleAlpha(void *h_MSLight, float xAlpha);
void __cdecl fn_vMSLightSetBigAlpha(void *h_MSLight, float xAlpha);
void __cdecl fn_vMSLightSetGiroPhare(void *h_MSLight, unsigned char bOnOff, float xStep);
void __cdecl fn_vMSLightSetPulse(void *h_MSLight, unsigned char bOnOff, float xStep, float xMaxRange);

unsigned char __cdecl fn_ucSetDsgVar(unsigned char ucId, unsigned char ucIndex,
                                     AI_tdstMind *p_stMind, AI_tdstGetSetParam *p_stGetSetParam);

unsigned char __cdecl IPT_fn_bIsValidated(struct IPT_tdstEntryElement_ *_hEntryElement);
float __cdecl IPT_fn_lGetAnalogicValue(struct IPT_tdstEntryElement_ *_hEntryElement);

extern char AI_PC_szSlotScoreBuf[16];
extern char AI_PC_szSlotDateBuf[16];
extern char AI_PC_szSlotNameBuf[8];

tdstNodeInterpret *__cdecl fn_p_stNamesFunc(
    HIE_tdstSuperObject *p_SuperObjPerso,
    tdstNodeInterpret *p_stTree,
    AI_tdstGetSetParam *p_stValue);

#include "AI/AI_Proto.h"
