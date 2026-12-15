#include <string.h>
#include "AI/AI_types.h"
#include "AI/AI_Struc.h"
#include "AI/AI_Mmg.h"
#include "AI/AIMacros.h"
#include "AI/DsgMem.h"
#include "AI/AI_Proto.h"
#include "AI/ActConst.h"
#include "AI/ActTable.h"
#include "AI/StrIntel.h"
#include "AI/DsgVarTable.h"
#include "SAI/SAI.h"
#include "MMG/MMG_alloc.h"
#include "GAM/GAM_types.h"
#include "AI/Brain.h"
#include "ERM/CpaError.h"
#include "MMG/CpaMmg.h"

/* 0x004C6680 */
void __cdecl fn_vReinitAIComport(AI_tdstMind *p_stMind)
{

    fn_vSetUltraOperatorPerso(NULL, NULL);

    if (p_stMind != NULL)
    {
        AI_tdstIntelligence *p_stReflexOrIntelligence;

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
AI_tdstDsgMem *__cdecl fn_p_stSimulateAllocDsgMem(
    char **p_ptr, AI_tdstDsgVar **p_p_stDsgVar, unsigned long ulSize)
{
    AI_tdstDsgMem *p_stDsgMem = NULL;
    p_stDsgMem = (AI_tdstDsgMem *)(*p_ptr);
    memset(*p_ptr, 0, sizeof(AI_tdstDsgMem));
    (*p_ptr) += sizeof(AI_tdstDsgMem);

    p_stDsgMem->p_p_stDsgVar = p_p_stDsgVar;
    p_stDsgMem->p_cDsgMemBufferInit = NULL;

    p_stDsgMem->p_cDsgMemBuffer =
        fn_p_cSimulateAllocDsgMemBuffer(p_ptr, ulSize);
    return p_stDsgMem;
}

/* 0x004C6840 */
AI_tdstIntelligence *__cdecl fn_p_stSimulateAllocIntelligence(
    char **p_ptr, AI_tdstScriptAI **p_p_stScriptAI,
    unsigned char ucActionTableNbEntry)
{
    AI_tdstIntelligence *p_stIntelligence = NULL;

    if ((*p_p_stScriptAI)->ulNbComport != 0)
    {
        p_stIntelligence = (AI_tdstIntelligence *)(*p_ptr);
        memset(*p_ptr, 0, sizeof(AI_tdstIntelligence));
        (*p_ptr) += sizeof(AI_tdstIntelligence);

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
        AI_tdstScriptAI    **p_p_stScriptAI = NULL;
        AI_tdstIntelligence *p_stIntelligenceOrReflex = NULL;

        char *ptr = (char *)(p_stMindDst + 1);

        p_stLoadedAIModel = AI_M_p_stGetAIModel(p_stMindSrc);
        AI_M_SetAIModel(p_stLoadedMind, p_stLoadedAIModel);

        p_p_stScriptAI = &AI_M_p_stGetIntelligenceScriptAIModel(p_stLoadedAIModel);
        if (*p_p_stScriptAI != NULL)
        {
            p_stLoadedMind->p_stIntelligence = (struct AI_tdstIntelligence_ *)
                fn_p_stSimulateAllocIntelligence(&ptr, p_p_stScriptAI,
                                                    (*p_p_stScriptAI)->ucActionTableNbEntry);
            p_stIntelligenceOrReflex = (AI_tdstIntelligence *)p_stMindSrc->p_stIntelligence;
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

        p_stIntelligenceOrReflex = (AI_tdstIntelligence *)p_stMindSrc->p_stIntelligence;
        if (p_stIntelligenceOrReflex != NULL)
        {
            p_stLoadedMind->p_stIntelligence->ulNoComportInit =
                p_stIntelligenceOrReflex->ulNoComportInit;
        }

        p_p_stScriptAI = &AI_M_p_stGetReflexScriptAIModel(p_stLoadedAIModel);
        if (*p_p_stScriptAI != NULL)
        {
            p_stLoadedMind->p_stReflex = (struct AI_tdstIntelligence_ *)
                fn_p_stSimulateAllocIntelligence(&ptr, p_p_stScriptAI,
                                                    (*p_p_stScriptAI)->ucActionTableNbEntry);

            p_stIntelligenceOrReflex = (AI_tdstIntelligence *)p_stMindSrc->p_stReflex;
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

        p_stIntelligenceOrReflex = (AI_tdstIntelligence *)p_stLoadedMind->p_stIntelligence;
        if (p_stIntelligenceOrReflex)
        {
            p_stIntelligenceOrReflex->p_stCurrentComport = (void *)p_stIntelligenceOrReflex->ulNoComportInit;
            p_stIntelligenceOrReflex->p_stPrevComport = p_stIntelligenceOrReflex->p_stCurrentComport;
        }
        p_stIntelligenceOrReflex = (AI_tdstIntelligence *)p_stLoadedMind->p_stReflex;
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
