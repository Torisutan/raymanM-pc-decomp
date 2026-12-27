

#include <string.h>

#include "AI.h"
#include "AI/Action.h"
#include "AI/AI_Struc.h"
#include "AI/AI_Mmg.h"
#include "AI/AIMacros.h"
#include "AI/DsgMem.h"
#include "AI/AI_Proto.h"
#include "AI/ActConst.h"
#include "AI/ActTable.h"
#include "AI/StrIntel.h"
#include "AI/ConvVar.h"
#include "SAI/SAI.h"
#include "GAM.h"
#include "ERM/CpaError.h"
#include "MMG/CpaMmg.h"
#include "AI/List.h"


unsigned char AI_g_ucMemoryBlockUsed;



















#include "AI/EnumVar.h"
#include "AI/AI_Erm.h"





unsigned char AI_g_ucDynamicAlloc = FALSE;








/* 0x004C6250 */
AI_tdstMind* fn_pstAllocMind(void)
{
    extern void* HMU_fn_p_vMalloc(unsigned int u32Size,
                                  unsigned char bTempMalloc);
    AI_tdstMind* p_stMind;

    p_stMind = HMU_fn_p_vMalloc(sizeof(AI_tdstMind), 0);
    p_stMind->p_stAIModel = NULL;
    p_stMind->p_stIntelligence = NULL;
    p_stMind->p_stReflex = NULL;
    p_stMind->p_stDsgMem = NULL;
    p_stMind->bDoingIntel = 0;

    return p_stMind;
}


void __cdecl fn_vFirstInitAIMemory(void)
{
    Erm_M_InitErrMsg(AI);
}


void AI_fn_vFirstInit(void)
{
    if (g_ucAIModuleId == 255)
        g_ucAIModuleId = Erm_fn_ucInitErrMsg();
}

/* 0x004C6290 */
ACP_tdxBool __cdecl fn_bDoIntelligencePerso(HIE_tdstSuperObject *p_SuperObjPerso)
{
    AI_tdstMind *p_stPerso = AI_M_stGetMindOfSuperObj(p_SuperObjPerso);

    AI_M_SetDoingIntel(p_stPerso, 1);


    if (AI_M_p_stGetIntelligence(p_stPerso) != NULL)
        return fn_bIntelligenceEngine(p_SuperObjPerso, AI_M_p_stGetIntelligence(p_stPerso));
    else
        return FALSE;
}

/* 0x004C62C0 */
ACP_tdxBool __cdecl fn_bDoReflexPerso(HIE_tdstSuperObject *p_SuperObjPerso)
{
    AI_tdstMind *p_stPerso = AI_M_stGetMindOfSuperObj(p_SuperObjPerso);

    AI_M_SetDoingIntel(p_stPerso, 0);


    if (AI_M_p_stGetReflex(p_stPerso) != NULL)
        return fn_bIntelligenceEngine(p_SuperObjPerso, AI_M_p_stGetReflex(p_stPerso));
    else
        return FALSE;
}


/* 0x004C62F0 */
void fn_vReinitDesignerVariablesWithFlags(AI_tdstMind* p_stMind, tdeObjectTreeInit eObjIniType)
{
    if (p_stMind != NULL)
    {
        if (p_stMind->p_stDsgMem != NULL)
        {
            char* ptrSrc = NULL;
            char* ptrDst = (char*)p_stMind->p_stDsgMem->p_cDsgMemBuffer;
            unsigned char ucVarId;

            if (p_stMind->p_stDsgMem->p_cDsgMemBufferInit == NULL)
            {
                ptrSrc = (char*)p_stMind->p_stAIModel->p_stDsgVar->p_cDsgMemDefaultInit;
            }
            else
            {
                ptrSrc = (char*)p_stMind->p_stDsgMem->p_cDsgMemBufferInit;
            }

            for (ucVarId = 0; ucVarId < p_stMind->p_stAIModel->p_stDsgVar->ucNbDsgVar; ucVarId++)
            {
                tdeDsgVarTypeId eDsgVarType = (*p_stMind->p_stDsgMem->p_p_stDsgVar)->p_stDsgVarInfo[ucVarId].eDsgVarTypeId;

                if (eDsgVarType == eDsgVarType_List)
                {
                    tdstList* p_stDstList = (tdstList*)(ptrDst + (*p_stMind->p_stDsgMem->p_p_stDsgVar)->p_stDsgVarInfo[ucVarId].ulOffsetInDsgMem);
                    tdstList* p_stSrcList = (tdstList*)(ptrSrc + (*p_stMind->p_stDsgMem->p_p_stDsgVar)->p_stDsgVarInfo[ucVarId].ulOffsetInDsgMem);

                    p_stDstList->p_hTabElt = p_stSrcList->p_hTabElt;
                    p_stDstList->ucNbElt = 0;
                    p_stDstList->ucMaxSize = p_stSrcList->ucMaxSize;
                }
                else
                {
                    tdeObjectTreeInit eFlags = (*p_stMind->p_stDsgMem->p_p_stDsgVar)->p_stDsgVarInfo[ucVarId].eInitType;

                    if (eObjIniType <= eFlags)
                    {
                        unsigned int ulMyVarOffset = (*p_stMind->p_stDsgMem->p_p_stDsgVar)->p_stDsgVarInfo[ucVarId].ulOffsetInDsgMem;
                        unsigned int ulMyVarSize;

                        if (fn_GetDsgVarType(eDsgVarType) == 42)
                        {
                            tdstArray* p_stArray = (tdstArray*)((char*)p_stMind->p_stAIModel->p_stDsgVar->p_cDsgMemDefaultInit + (*p_stMind->p_stDsgMem->p_p_stDsgVar)->p_stDsgVarInfo[ucVarId].ulOffsetInDsgMem);
                            ulMyVarSize = fn_ulSizeOfDsgVar(eDsgVarType, p_stArray->ucMaxSize);
                        }
                        else
                            ulMyVarSize = fn_ulSizeOfDsgVar(eDsgVarType, 0);
                        memcpy(ptrDst + ulMyVarOffset, ptrSrc + ulMyVarOffset, ulMyVarSize);
                    }
                }
            }
        }
    }
}

/* 0x004C6410 */
void __cdecl ReinitDesignerVariables(AI_tdstMind *p_stMind)
{
    if (p_stMind != NULL)
    {

        if (p_stMind->p_stDsgMem != NULL)
        {
            char         *ptrSrc = NULL;
            char         *ptrDst = p_stMind->p_stDsgMem->p_cDsgMemBuffer;
            unsigned char ucVarId;


            if (p_stMind->p_stDsgMem->p_cDsgMemBufferInit == NULL)
            {

                ptrSrc = AI_M_GetDsgVarModel(p_stMind)->p_cDsgMemDefaultInit;
            }
            else
            {

                ptrSrc = p_stMind->p_stDsgMem->p_cDsgMemBufferInit;
            }


            for (ucVarId = 0; ucVarId < AI_M_GetDsgVarModel(p_stMind)->ucNbDsgVar; ucVarId++)
            {
                unsigned long eDsgVarType = M_GetDsgVarType(p_stMind, ucVarId);
                tdeObjectTreeInit eFlags  = M_GetDsgVarInitType(p_stMind, ucVarId);

                if (eFlags != OTI_WhenGameStart)
                {

                    unsigned long ulMyVarOffset = M_GetDsgVarOffset(p_stMind, ucVarId);
                    unsigned long ulMyVarSize;

                    if (fn_GetDsgVarType(eDsgVarType) == E_vt_Array)
                    {
                        tdstArray *p_stArray = (tdstArray *)M_GetDsgVarAddrDefault(p_stMind, ucVarId);
                        ulMyVarSize = fn_ulSizeOfDsgVar(eDsgVarType, p_stArray->ucMaxSize);
                    }
                    else
                        ulMyVarSize = fn_ulSizeOfDsgVar(eDsgVarType, 0);
                    memcpy(ptrDst + ulMyVarOffset, ptrSrc + ulMyVarOffset, ulMyVarSize);
                }
            }
        }
    }
}











void fn_vInsertOneDsgVarInSAI(void *p_vAddr, enum tdeDsgVarTypeId_ eDsgVarType, SAI_tdeFlags eFlags)
{
    switch (eDsgVarType)
    {
    case eDsgVarType_Comport:
    case eDsgVarType_Action:
    case eDsgVarType_GameMaterial:
    case eDsgVarType_VisualMaterial:
    case eDsgVarType_Perso:
    case eDsgVarType_WayPoint:
        SAI_fn_bInsertPointerInTable(p_vAddr, eFlags);
        break;
    case eDsgVarType_List:
    case eDsgVarType_IntegerArray:
    case eDsgVarType_FloatArray:
    case eDsgVarType_VectorArray:
    case eDsgVarType_PersoArray:
    case eDsgVarType_WayPointArray:
    case eDsgVarType_GraphArray:
    case eDsgVarType_TextArray:
    case eDsgVarType_SoundEventArray:
        break;
    default:
        SAI_fn_bInsertArrayInTable(p_vAddr, fn_ulSizeOfDsgVar(eDsgVarType, 0), eFlags);
        break;
    }
}


void __cdecl AI_fn_vInsertDsgVarInSAI(AI_tdstMind *p_stMind)
{
  if (p_stMind!=NULL)
  {

    if ( (AI_M_p_stGetDsgMem(p_stMind) != NULL) && (AI_M_p_stGetDsgVar(p_stMind)!=NULL) )
    {
	  unsigned char ucVarId;

      for (ucVarId=0;ucVarId<M_GetNbDsgVar(p_stMind);ucVarId++)
	  {
        SAI_tdeFlags eFlags=(SAI_tdeFlags)M_GetDsgVarSaveType(p_stMind,ucVarId);

		if (eFlags!=(SAI_tdeFlags) 0)
		{

          char *p_MyVarAddr=(char*) M_GetDsgVarAddr(p_stMind,ucVarId);
		  unsigned long eDsgVarType=M_GetDsgVarType(p_stMind,ucVarId);


		  if (fn_GetDsgVarType(eDsgVarType)==E_vt_Array)
		  {
			unsigned char ucIndex=0;
			tdstArray *p_stArray=(tdstArray*) p_MyVarAddr;
			unsigned long eDsgVarTypeId=M_ARRAY_TYPE(p_stArray);

			for (ucIndex=0;ucIndex<M_ARRAY_SIZE(p_stArray);ucIndex++)
			{
				p_MyVarAddr=(char*) M_ARRAY_ELEMENT(p_stArray,ucIndex);
				fn_vInsertOneDsgVarInSAI(p_MyVarAddr,eDsgVarTypeId,eFlags);
			}
		  }
		  else
		  {
			fn_vInsertOneDsgVarInSAI(p_MyVarAddr,eDsgVarType,eFlags);
		  }
		}
	  }
	}
  }
}

/* 0x004C6680 */
void __cdecl fn_vReinitAIComport(AI_tdstMind *p_stMind)
{

    fn_vSetUltraOperatorPerso(NULL, NULL);

    if (p_stMind != NULL)
    {
        tdstIntelligence *p_stReflexOrIntelligence;


        if ((p_stReflexOrIntelligence = AI_M_p_stGetIntelligence(p_stMind)) != NULL)
        {
            fn_vReinitComport(p_stReflexOrIntelligence);
        }


        if ((p_stReflexOrIntelligence = AI_M_p_stGetReflex(p_stMind)) != NULL)
        {
            fn_vReinitComport(p_stReflexOrIntelligence);
        }
    }
}

/* 0x004C66C0 */
void __cdecl fn_vReinitAI(AI_tdstMind *p_stMind)
{
    if (p_stMind != NULL)
    {
        fn_vReinitAIComport(p_stMind);
        ReinitDesignerVariables(p_stMind);
    }
}

/* 0x004C66E0 */
void __cdecl fn_vReinitAIComportWithFlags(AI_tdstMind *p_stMind, tdeObjectTreeInit eObjIniType)
{
    eObjIniType = eObjIniType;
    fn_vReinitAIComport(p_stMind);
}

void __cdecl fn_vReinitDesignerVariablesWithFlags(AI_tdstMind *p_stMind, tdeObjectTreeInit eObjIniType);

/* 0x004C66F0 */
void __cdecl fn_vReinitAIWithFlags(AI_tdstMind *p_stMind, tdeObjectTreeInit eObjIniType)
{
    if (p_stMind != NULL)
    {

        fn_vReinitAIComportWithFlags(p_stMind, eObjIniType);


        fn_vReinitDesignerVariablesWithFlags(p_stMind, eObjIniType);
    }
}

/* 0x004C6720 */
char *__cdecl fn_p_cSimulateAllocDsgMemBuffer(char **p_ptr,
                                                 unsigned long ulSize)
{
    char *p_cDsgMemBuffer = NULL;
    p_cDsgMemBuffer = (char *)(*p_ptr);
    (*p_ptr) += ulSize * sizeof(char);

    memset(p_cDsgMemBuffer, 0, ulSize);
    return p_cDsgMemBuffer;
}

/* 0x004C6750 */
tdstDsgMem *__cdecl fn_p_stSimulateAllocDsgMem(
    char **p_ptr, tdstDsgVar **p_p_stDsgVar, unsigned long ulSize)
{
    tdstDsgMem *p_stDsgMem = NULL;
    p_stDsgMem = (tdstDsgMem *)(*p_ptr);
    memset(*p_ptr, 0, sizeof(tdstDsgMem));
    (*p_ptr) += sizeof(tdstDsgMem);

    p_stDsgMem->p_p_stDsgVar = p_p_stDsgVar;
    p_stDsgMem->p_cDsgMemBufferInit = NULL;

    p_stDsgMem->p_cDsgMemBuffer =
        fn_p_cSimulateAllocDsgMemBuffer(p_ptr, ulSize);
    return p_stDsgMem;
}

/* 0x004C6790 */
tdstActionTableEntry *__cdecl fn_p_stSimulateAllocActionTableEntry(
    char **p_ptr,
    unsigned char ucActionTableNbEntry)
{
    tdstActionTableEntry *p_stActionTableEntry = NULL;
    p_stActionTableEntry = (tdstActionTableEntry *)(*p_ptr);
    memset(*p_ptr, 0,
           ucActionTableNbEntry * sizeof(tdstActionTableEntry));
    (*p_ptr) += (ucActionTableNbEntry * sizeof(tdstActionTableEntry));
    return p_stActionTableEntry;
}

/* 0x004C67D0 */
tdstActionTable *__cdecl fn_p_stSimulateAllocActionTable(
    char **p_ptr,
    unsigned char ucActionTableNbEntry)
{
    tdstActionTable      *p_stActionTable = NULL;
    tdstActionTableEntry *p_stEntry       = NULL;
    unsigned char            ucNEntry;

    if (ucActionTableNbEntry != 0)
    {
        p_stActionTable = (tdstActionTable *)(*p_ptr);
        memset(*p_ptr, 0, sizeof(tdstActionTable));
        (*p_ptr) += sizeof(tdstActionTable);
    }
    else
    {
        return NULL;
    }

    p_stActionTable->ucNbEntries = ucActionTableNbEntry;
    p_stActionTable->p_stEntry =
        fn_p_stSimulateAllocActionTableEntry(p_ptr, ucActionTableNbEntry);

    p_stActionTable->ucNbEntriesUsed = 0;
    p_stActionTable->ucCurrentEntry  = 0;

    for (ucNEntry = 0, p_stEntry = p_stActionTable->p_stEntry;
         ucNEntry < ucActionTableNbEntry;
         ucNEntry++, p_stEntry++)
    {
        p_stEntry->bUseDefaultActionReturn = g_ucUseDefaultActionReturn;
        p_stEntry->ucNewActionReturn       = g_ucNewActionReturn;
    }

    return p_stActionTable;
}

/* 0x004C6840 */
tdstIntelligence *__cdecl fn_p_stSimulateAllocIntelligence(
    char **p_ptr, tdstScriptAI **p_p_stScriptAI,
    unsigned char ucActionTableNbEntry)
{
    tdstIntelligence *p_stIntelligence = NULL;

    if ((*p_p_stScriptAI)->ulNbComport != 0)
    {
        p_stIntelligence = (tdstIntelligence *)(*p_ptr);
        memset(*p_ptr, 0, sizeof(tdstIntelligence));
        (*p_ptr) += sizeof(tdstIntelligence);

        p_stIntelligence->p_p_stScriptAI = p_p_stScriptAI;

        p_stIntelligence->ulNoComportInit =
            (*p_p_stScriptAI)->ulNoComportInitDefault;

        p_stIntelligence->p_stActionTable =
            fn_p_stSimulateAllocActionTable(p_ptr, ucActionTableNbEntry);
    }

    return p_stIntelligence;
}

/* 0x004C6890 */
void __cdecl fn_vSimulateMindAllocationFromAnotherMind(AI_tdstMind *p_stMindSrc,
                                                       AI_tdstMind *p_stMindDst)
{
    if ((p_stMindSrc != NULL) && (p_stMindDst != NULL))
    {
        AI_tdstAIModel      *p_stLoadedAIModel;
        AI_tdstMind         *p_stLoadedMind = p_stMindDst;
        tdstScriptAI    **p_p_stScriptAI = NULL;
        tdstIntelligence *p_stIntelligenceOrReflex = NULL;

        char *ptr = (char *)(p_stMindDst + 1);


        p_stLoadedAIModel = AI_M_p_stGetAIModel(p_stMindSrc);
        AI_M_SetAIModel(p_stLoadedMind, p_stLoadedAIModel);


        p_p_stScriptAI = &AI_M_p_stGetIntelligenceScriptAIModel(p_stLoadedAIModel);
        if (*p_p_stScriptAI != NULL)
        {
            p_stLoadedMind->p_stIntelligence = (struct tdstIntelligence_ *)
                fn_p_stSimulateAllocIntelligence(&ptr, p_p_stScriptAI,
                                                    (*p_p_stScriptAI)->ucActionTableNbEntry);
            p_stIntelligenceOrReflex = (tdstIntelligence *)p_stMindSrc->p_stIntelligence;
            if (p_stIntelligenceOrReflex != NULL)
            {
                p_stLoadedMind->p_stIntelligence->ulNoComportInit =
                    p_stIntelligenceOrReflex->ulNoComportInit;
            }
        }
        else
        {
            p_stLoadedMind->p_stIntelligence = NULL;
        }

        p_stIntelligenceOrReflex = (tdstIntelligence *)p_stMindSrc->p_stIntelligence;
        if (p_stIntelligenceOrReflex != NULL)
        {
            p_stLoadedMind->p_stIntelligence->ulNoComportInit =
                p_stIntelligenceOrReflex->ulNoComportInit;
        }


        p_p_stScriptAI = &AI_M_p_stGetReflexScriptAIModel(p_stLoadedAIModel);
        if (*p_p_stScriptAI != NULL)
        {
            p_stLoadedMind->p_stReflex = (struct tdstIntelligence_ *)
                fn_p_stSimulateAllocIntelligence(&ptr, p_p_stScriptAI,
                                                    (*p_p_stScriptAI)->ucActionTableNbEntry);

            p_stIntelligenceOrReflex = (tdstIntelligence *)p_stMindSrc->p_stReflex;
            if (p_stIntelligenceOrReflex != NULL)
            {
                p_stLoadedMind->p_stReflex->ulNoComportInit =
                    p_stIntelligenceOrReflex->ulNoComportInit;
            }
        }
        else
        {
            p_stLoadedMind->p_stReflex = NULL;
        }


        p_stLoadedMind->p_stDsgMem = NULL;
        if (AI_M_p_stGetDsgVar(p_stLoadedMind) != NULL)
        {
            if (AI_M_p_stGetDsgVar(p_stLoadedMind)->ulSize != 0)
            {
                p_stLoadedMind->p_stDsgMem =
                    fn_p_stSimulateAllocDsgMem(&ptr, &AI_M_p_stGetDsgVar(p_stLoadedMind),
                                                  AI_M_p_stGetDsgVar(p_stLoadedMind)->ulSize);
                *(p_stLoadedMind->p_stDsgMem->p_p_stDsgVar) = *(p_stMindSrc->p_stDsgMem->p_p_stDsgVar);


                if (p_stMindSrc->p_stDsgMem->p_cDsgMemBufferInit != NULL)
                {
                    p_stLoadedMind->p_stDsgMem->p_cDsgMemBufferInit =
                        fn_p_cSimulateAllocDsgMemBuffer(&ptr, AI_M_p_stGetDsgVar(p_stLoadedMind)->ulSize);


                    memcpy(p_stLoadedMind->p_stDsgMem->p_cDsgMemBufferInit,
                           p_stMindSrc->p_stDsgMem->p_cDsgMemBufferInit,
                           AI_M_p_stGetDsgVar(p_stLoadedMind)->ulSize);
                }
            }
        }


        p_stIntelligenceOrReflex = (tdstIntelligence *)p_stLoadedMind->p_stIntelligence;
        if (p_stIntelligenceOrReflex)
        {
            p_stIntelligenceOrReflex->p_stCurrentComport = (void *)p_stIntelligenceOrReflex->ulNoComportInit;
            p_stIntelligenceOrReflex->p_stPrevComport = p_stIntelligenceOrReflex->p_stCurrentComport;
        }
        p_stIntelligenceOrReflex = (tdstIntelligence *)p_stLoadedMind->p_stReflex;
        if (p_stIntelligenceOrReflex)
        {
            p_stIntelligenceOrReflex->p_stCurrentComport = (void *)p_stIntelligenceOrReflex->ulNoComportInit;
            p_stIntelligenceOrReflex->p_stPrevComport = p_stIntelligenceOrReflex->p_stCurrentComport;
        }
        if (p_stLoadedMind->p_stDsgMem != NULL)
        {

            if (p_stLoadedMind->p_stDsgMem->p_cDsgMemBufferInit == NULL)
            {

                memcpy(p_stLoadedMind->p_stDsgMem->p_cDsgMemBuffer,
                       AI_M_p_stGetDsgVar(p_stLoadedMind)->p_cDsgMemDefaultInit,
                       AI_M_p_stGetDsgVar(p_stLoadedMind)->ulSize);
            }
            else
            {

                memcpy(p_stLoadedMind->p_stDsgMem->p_cDsgMemBuffer,
                       p_stLoadedMind->p_stDsgMem->p_cDsgMemBufferInit,
                       AI_M_p_stGetDsgVar(p_stLoadedMind)->ulSize);
            }
        }
    }
}


void fn_vSecondPassOfMindLoading(AI_tdxHandleToMind p_stMind, ACP_tdxBool _bPersoInFix, enum tdeObjectTreeInit_ _eObjectInit)
{
}


void fn_vTestUnusedComport()
{
}
