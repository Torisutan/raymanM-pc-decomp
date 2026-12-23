#include "CPA_std.h"
#include "AI/GSParam.h"
#include "FIL/FIL_Pub.h"
#include "GAM/GamSave2.h"
#include "MMG/CpaMmg.h"
#include "AI/AITools.h"
#include <stdio.h>
#include <string.h>

extern struct SAV2_tdstElement_* SAV2_fn_p_stFindElementByNameExpanded(char* p_szElementName);
extern void SAV2_fn_vFreeAnElement(struct SAV2_tdstElement_* p_stElement);
extern void SAV2_fn_vSetAValueAtIndex(char* p_szElementName, unsigned int ulElementNumber, void* p_stParam);
extern void SAV2_fn_xGetAValueAtIndex(char* p_szElementName, unsigned int ulElementNumber, void* p_stParam);
extern int SAV2_g_hExistSaveOnDisk;
extern unsigned char SAV2_ExitCode;

extern SAV2_tdeDataType SAV2_fn_eGetType(SAV2_tdstElement* p_stElement);
extern SAV2_tdeDataType SAV2_fn_eGiveElementTypeFromAIType(tdeVariableType _eIAType);
extern void FUN_004406e0(void *p_vData);

extern unsigned char g_ucSAV2ModuleId;
extern unsigned char SAV2_g_ulSizeByType[7];
extern SAV2_tdstList SAV2_g_stList;
extern enum SAV2_tdeDataType_ SAV2_fn_eGetType(SAV2_tdstElement* p_stElement);
extern enum SAV2_tdeDataType_ SAV2_fn_eGiveElementTypeFromAIType(tdeVariableType _eIAType);
extern void* SAV2_fn_p_vMalloc(unsigned int ulSize);
extern char* Strchr(char* p_cString, int cChar);

void* SAV2_fn_p_vMalloc(unsigned int ulSize)
{
    void* p_vPtr;

    Mmg_fn_v_SetModeAlloc(g_ucSAV2ModuleId, 0, 0);
    p_vPtr = fn_p_vGenAlloc(ulSize, 0);
    if (p_vPtr != NULL)
        memset(p_vPtr, 0, ulSize);
    return p_vPtr;
}

void FUN_004406e0(void *p_vData)
{
    if (p_vData != NULL)
    {
        Mmg_fn_v_SetModeAlloc(g_ucSAV2ModuleId, 0, 0);
        fn_vGenFree(p_vData, 0);
    }
}

extern void FUN_004408b0(SAV2_tdstElement *p_stElement, unsigned char bStatic, unsigned char bSave, unsigned char ucType);
extern unsigned char FUN_004408d0(SAV2_tdstElement *p_stElement);
extern unsigned char FUN_00440950(SAV2_tdeDataType eType, tdeVariableType _eIAType);
extern SAV2_tdstElement *FUN_00440970(char *p_szElementName, unsigned char bStatic, unsigned char bSave, unsigned char ucType);
extern void SAV2_fn_vDeletePipelineElement(char *p_szElementName);

void SAV2_fn_vFindGoodTypeAndOptionsFromString(char* p_szElementOptions, SAV2_tdeDataType* p_ucType, unsigned char* p_bStatic, unsigned char* p_bSave)
{
    *p_ucType = SAV2_eU8;
    *p_bStatic = 0;
    *p_bSave = 0;

    if ((strchr(p_szElementOptions, 'S') != NULL) || (strchr(p_szElementOptions, 's') != NULL))
        *p_bStatic = 1;
    else if ((strchr(p_szElementOptions, 'D') != NULL) || (strchr(p_szElementOptions, 'd') != NULL))
        *p_bStatic = 0;

    if ((strchr(p_szElementOptions, 'O') != NULL) || (strchr(p_szElementOptions, 'o') != NULL))
        *p_bSave = 1;
    else if ((strchr(p_szElementOptions, 'N') != NULL) || (strchr(p_szElementOptions, 'n') != NULL))
        *p_bSave = 0;

    if ((strchr(p_szElementOptions, 'C') != NULL) || (strchr(p_szElementOptions, 'c') != NULL))
        *p_ucType = SAV2_eU8;
    else if ((strchr(p_szElementOptions, 'W') != NULL) || (strchr(p_szElementOptions, 'w') != NULL))
        *p_ucType = SAV2_eU16;
    else if ((strchr(p_szElementOptions, 'L') != NULL) || (strchr(p_szElementOptions, 'l') != NULL))
        *p_ucType = SAV2_eU32;
    else if ((strchr(p_szElementOptions, 'F') != NULL) || (strchr(p_szElementOptions, 'f') != NULL))
        *p_ucType = SAV2_eFloat;
    else if ((strchr(p_szElementOptions, 'V') != NULL) || (strchr(p_szElementOptions, 'v') != NULL))
        *p_ucType = SAV2_eVector;
    else if ((strchr(p_szElementOptions, 'T') != NULL) || (strchr(p_szElementOptions, 't') != NULL))
        *p_ucType = SAV2_eString;
}

void FUN_004408b0(SAV2_tdstElement *p_stElement, unsigned char bStatic, unsigned char bSave, unsigned char ucType)
{
    p_stElement->ucDataInformation = (unsigned char)((bStatic * 0x10) | (bSave * 0x30) | ucType);
}

unsigned char FUN_004408d0(SAV2_tdstElement *p_stElement)
{
    return (unsigned char)(p_stElement->ucDataInformation & 0x20);
}

SAV2_tdstElement *FUN_00440970(char *p_szElementName, unsigned char bStatic, unsigned char bSave, unsigned char ucType)
{
    SAV2_tdstElement *p_stElement;

    p_stElement = (SAV2_tdstElement *)SAV2_fn_p_vMalloc(sizeof(SAV2_tdstElement));
    p_stElement->p_szElementName = (long)SAV2_fn_p_vMalloc(strlen(p_szElementName) + 1);
    strcpy((char *)p_stElement->p_szElementName, p_szElementName);
    p_stElement->uData.p_vArray = 0;
    FUN_004408b0(p_stElement, bStatic, bSave, ucType);
    return p_stElement;
}

SAV2_tdstElement* SAV2_fn_p_stFindElementByName(char* p_szElementName)
{
    SAV2_tdstElement* p_stElement;

    for (p_stElement = SAV2_g_stList.SAV2_ListAnchor.hFirstElementDyn; p_stElement != NULL; p_stElement = p_stElement->hNextBrotherDyn)
    {
        if (_stricmp((char*)p_stElement->p_szElementName, p_szElementName) == 0)
            return p_stElement;
    }

    return NULL;
}

extern void FUN_004408b0(SAV2_tdstElement *p_stElement, unsigned char bStatic, unsigned char bSave, unsigned char ucType);
extern unsigned char FUN_004408d0(SAV2_tdstElement *p_stElement);
extern unsigned char FUN_00440950(SAV2_tdeDataType eType, tdeVariableType _eIAType);
extern SAV2_tdstElement *FUN_00440970(char *p_szElementName, unsigned char bStatic, unsigned char bSave, unsigned char ucType);
extern void SAV2_fn_vDeletePipelineElement(char *p_szElementName);

SAV2_tdeDataType SAV2_fn_eGiveElementTypeFromAIType(tdeVariableType _eIAType)
{
    SAV2_tdeDataType eDataType = 0;

    if ((_eIAType == E_vt_Boolean) || (_eIAType == E_vt__128To127) || (_eIAType == E_vt_0To255))
        eDataType = SAV2_eU8;
    else if ((_eIAType == E_vt__32768To32767) || (_eIAType == E_vt_0To65535))
        eDataType = SAV2_eU16;
    else if ((_eIAType == E_vt_Integer) || (_eIAType == 7))
        eDataType = SAV2_eU32;
    else if (_eIAType == E_vt_Float)
        eDataType = SAV2_eFloat;
    else if (_eIAType == E_vt_Vector)
        eDataType = SAV2_eVector;
    else if ((_eIAType == 9) || (_eIAType == E_vt_Text))
        eDataType = SAV2_eString;

    return eDataType;
}

unsigned char FUN_00440950(SAV2_tdeDataType eType, tdeVariableType _eIAType)
{
    unsigned char bOk = 0;

    if (eType == SAV2_fn_eGiveElementTypeFromAIType(_eIAType))
        bOk = 1;
    return bOk;
}

unsigned char SAV2_fn_bIsExist(char* p_szElementName)
{
    return (SAV2_fn_p_stFindElementByNameExpanded(p_szElementName) != NULL) ? 1 : 0;
}

void SAV2_fn_vDeclareAField(char* p_szElementName, int ucType, unsigned int ulNumberOfElement, unsigned char bStatic, unsigned char bSave)
{
    SAV2_tdstElement* p_stElement;

    p_stElement = SAV2_fn_p_stFindElementByNameExpanded(p_szElementName);
    if (p_stElement != NULL)
        SAV2_fn_vFreeAnElement(p_stElement);

    p_stElement = FUN_00440970(p_szElementName, bStatic, bSave, ucType);
    p_stElement->ucNumberOfData = (unsigned char)ulNumberOfElement;
    if (ulNumberOfElement != 1)
        p_stElement->uData.p_vArray = (long)SAV2_fn_p_vMalloc(SAV2_g_ulSizeByType[ucType] * ulNumberOfElement);

    if (p_stElement->hNextBrotherDyn != NULL)
        p_stElement->hNextBrotherDyn->hPrevBrotherDyn = p_stElement->hPrevBrotherDyn;
    if (p_stElement->hPrevBrotherDyn != NULL)
        p_stElement->hPrevBrotherDyn->hNextBrotherDyn = p_stElement->hNextBrotherDyn;
    if (p_stElement->hFatherDyn != NULL)
    {
        p_stElement->hFatherDyn->lNumberOfElementsDyn--;
        if (p_stElement->hFatherDyn->hFirstElementDyn == p_stElement)
            p_stElement->hFatherDyn->hFirstElementDyn = p_stElement->hNextBrotherDyn;
        if (p_stElement->hFatherDyn->hLastElementDyn == p_stElement)
            p_stElement->hFatherDyn->hLastElementDyn = p_stElement->hPrevBrotherDyn;
    }
    p_stElement->hNextBrotherDyn = NULL;
    p_stElement->hPrevBrotherDyn = NULL;
    p_stElement->hFatherDyn = NULL;

    p_stElement->hNextBrotherDyn = NULL;
    p_stElement->hPrevBrotherDyn = SAV2_g_stList.SAV2_ListAnchor.hLastElementDyn;
    p_stElement->hFatherDyn = &SAV2_g_stList.SAV2_ListAnchor;
    if (SAV2_g_stList.SAV2_ListAnchor.hFirstElementDyn == NULL)
        SAV2_g_stList.SAV2_ListAnchor.hFirstElementDyn = p_stElement;
    else
        SAV2_g_stList.SAV2_ListAnchor.hLastElementDyn->hNextBrotherDyn = p_stElement;
    SAV2_g_stList.SAV2_ListAnchor.hLastElementDyn = p_stElement;
    SAV2_g_stList.SAV2_ListAnchor.lNumberOfElementsDyn++;
}

void SAV2_fn_vDeleteAField(char* p_szElementName)
{
    struct SAV2_tdstElement_* p_stElement;
    p_stElement = SAV2_fn_p_stFindElementByNameExpanded(p_szElementName);
    if (p_stElement != NULL)
        SAV2_fn_vFreeAnElement(p_stElement);
}

void SAV2_fn_vDeleteAllPipeline(void)
{
    SAV2_tdstElement* p_stNextElement;
    SAV2_tdstElement* p_stElement;

    p_stElement = SAV2_g_stList.SAV2_ListAnchor.hFirstElementDyn;
    p_stNextElement = (p_stElement != NULL) ? p_stElement->hNextBrotherDyn : NULL;
    while (p_stElement != NULL)
    {
        SAV2_fn_vDeletePipelineElement((char*)p_stElement->p_szElementName);
        p_stElement = p_stNextElement;
        p_stNextElement = (p_stElement != NULL) ? p_stElement->hNextBrotherDyn : NULL;
    }
}

void SAV2_fn_vDeletePipelineElement(char* p_szElementName)
{
    SAV2_tdstElement* p_stElement;
    p_stElement = SAV2_fn_p_stFindElementByNameExpanded(p_szElementName);
    if ((p_stElement != NULL) && ((p_stElement->ucDataInformation & 0x10) == 0))
        SAV2_fn_vFreeAnElement(p_stElement);
}

void SAV2_fn_vDeleteAllList(void)
{
    SAV2_tdstElement* p_stNextElement;
    SAV2_tdstElement* p_stElement;
    memset(&SAV2_g_stList.stListHeader, 0, sizeof(SAV2_tdstHeader));
    p_stElement = SAV2_g_stList.SAV2_ListAnchor.hFirstElementDyn; p_stNextElement = (p_stElement != NULL) ? p_stElement->hNextBrotherDyn : NULL; while (p_stElement != NULL)
    {
        SAV2_fn_vFreeAnElement(p_stElement);
        p_stElement = p_stNextElement; p_stNextElement = (p_stElement != NULL) ? p_stElement->hNextBrotherDyn : NULL; }
}

void FUN_00440ca0(void)
{
    SAV2_tdstElement* p_stNextElement;
    SAV2_tdstElement* p_stElement;

    p_stElement = SAV2_g_stList.SAV2_ListAnchor.hFirstElementDyn;
    p_stNextElement = (p_stElement != NULL) ? p_stElement->hNextBrotherDyn : NULL;
    while (p_stElement != NULL)
    {
        if (FUN_004408d0(p_stElement))
            SAV2_fn_vFreeAnElement(p_stElement);
        else
            printf("\nVar name: %s", (char*)p_stElement->p_szElementName);
        p_stElement = p_stNextElement;
        p_stNextElement = (p_stElement != NULL) ? p_stElement->hNextBrotherDyn : NULL;
    }
}

void SAV2_fn_vSetAValueAtIndex(char* p_szElementName, unsigned int ulElementNumber, void* p_stParam)
{
    char* p_szString;
    tdstGetSetParam* p_stParamAI = (tdstGetSetParam*)p_stParam;
    SAV2_tdstElement* p_stElement;

    p_stElement = SAV2_fn_p_stFindElementByNameExpanded(p_szElementName);
    if (p_stElement == NULL)
        return;

    if (FUN_00440950((SAV2_tdeDataType)(p_stElement->ucDataInformation & 0x0F), p_stParamAI->eType))
    {
        if (ulElementNumber < p_stElement->ucNumberOfData)
        {
            if (p_stElement->ucNumberOfData == 1)
            {
                switch (p_stElement->ucDataInformation & 0x0F)
                {
                case SAV2_eU8:
                    p_stElement->uData.u8Data = p_stParamAI->uParam.ucValue;
                    break;
                case SAV2_eU16:
                    p_stElement->uData.u16Data = p_stParamAI->uParam.uwValue;
                    break;
                case SAV2_eU32:
                    p_stElement->uData.u32Data = p_stParamAI->uParam.ulValue;
                    break;
                case SAV2_eFloat:
                    p_stElement->uData.fFloat = p_stParamAI->uParam.xValue;
                    break;
                case SAV2_eVector:
                    if (p_stElement->uData.p_stVector != NULL) FUN_004406e0(p_stElement->uData.p_stVector);
                    p_stElement->uData.p_stVector = (MTH3D_tdstVector*)SAV2_fn_p_vMalloc(sizeof(MTH3D_tdstVector));
                    *p_stElement->uData.p_stVector = *(MTH3D_tdstVector*)&p_stParamAI->uParam;
                    break;
                case SAV2_eString:
                    p_szString = fn_szGetStringFromTextOrStringParam(p_stParamAI);
                    if (p_stElement->uData.p_szString != 0)
                        FUN_004406e0(p_stElement->uData.p_szString);
                    p_stElement->uData.p_szString = (int)SAV2_fn_p_vMalloc(strlen(p_szString) + 1);
                    strcpy((char*)p_stElement->uData.p_szString, p_szString);

                    if (strstr(p_szElementName, "sg_names") || strstr(p_szElementName, "currentgamename"))
                    {
                        if (strchr((char*)p_stElement->uData.p_szString, '\\') != NULL)
                            *strchr((char*)p_stElement->uData.p_szString, '\\') = 0;
                    }
                    break;
                }
            }
            else
            {
                switch (p_stElement->ucDataInformation & 0x0F)
                {
                case SAV2_eU8:
                    ((unsigned char*)p_stElement->uData.p_vArray)[ulElementNumber] = p_stParamAI->uParam.ucValue;
                    break;
                case SAV2_eU16:
                    ((unsigned short*)p_stElement->uData.p_vArray)[ulElementNumber] = p_stParamAI->uParam.uwValue;
                    break;
                case SAV2_eU32:
                    ((unsigned int*)p_stElement->uData.p_vArray)[ulElementNumber] = p_stParamAI->uParam.ulValue;
                    break;
                case SAV2_eFloat:
                    ((float*)p_stElement->uData.p_vArray)[ulElementNumber] = p_stParamAI->uParam.xValue;
                    break;
                case SAV2_eVector:
                    if (((MTH3D_tdstVector**)p_stElement->uData.p_vArray)[ulElementNumber] != NULL) FUN_004406e0(((MTH3D_tdstVector**)p_stElement->uData.p_vArray)[ulElementNumber]);
                    ((MTH3D_tdstVector**)p_stElement->uData.p_vArray)[ulElementNumber] = (MTH3D_tdstVector*)SAV2_fn_p_vMalloc(sizeof(MTH3D_tdstVector));
                    *((MTH3D_tdstVector**)p_stElement->uData.p_vArray)[ulElementNumber] = *(MTH3D_tdstVector*)&p_stParamAI->uParam;
                    break;
                case SAV2_eString:
                    p_szString = fn_szGetStringFromTextOrStringParam(p_stParamAI);
                    if (((char**)p_stElement->uData.p_vArray)[ulElementNumber] != NULL)
                        FUN_004406e0(((char**)p_stElement->uData.p_vArray)[ulElementNumber]);
                    ((char**)p_stElement->uData.p_vArray)[ulElementNumber] = (char*)SAV2_fn_p_vMalloc(strlen(p_szString) + 1);
                    strcpy(((char**)p_stElement->uData.p_vArray)[ulElementNumber], p_szString);

                    if (strstr(p_szElementName, "sg_names") || strstr(p_szElementName, "currentgamename"))
                    {
                        if (strchr(((char**)p_stElement->uData.p_vArray)[ulElementNumber], '\\') != NULL)
                            *strchr(((char**)p_stElement->uData.p_vArray)[ulElementNumber], '\\') = 0;
                    }
                    break;
                }
            }
        }
    }
}

void SAV2_fn_vSetASingleValue(char* p_szElementName, void* p_stParam)
{
    SAV2_fn_vSetAValueAtIndex(p_szElementName, 0, p_stParam);
}

void SAV2_fn_xGetASingleValue(char* p_szElementName, void* p_stParam)
{
    SAV2_fn_xGetAValueAtIndex(p_szElementName, 0, p_stParam);
}

void SAV2_fn_vSetValueForSave(char* p_szElementName, void* p_stParam)
{

    SAV2_fn_vDeclareAField(p_szElementName, (unsigned char)SAV2_fn_eGiveElementTypeFromAIType(((tdstGetSetParam*)p_stParam)->eType), 1, 1, 1);
    SAV2_fn_vSetASingleValue(p_szElementName, p_stParam);
}

void SAV2_fn_vSetASingleValue(char* p_szElementName, void* p_stParam);

void SAV2_fn_vSetValueInPipeline(char* p_szElementName, void* p_stParam)
{
    SAV2_fn_vDeclareAField(p_szElementName, (unsigned char)SAV2_fn_eGiveElementTypeFromAIType(((tdstGetSetParam*)p_stParam)->eType), 1, 0, 0);
    SAV2_fn_vSetASingleValue(p_szElementName, p_stParam);
}

unsigned char SAV2_fn_ucGetNumberOfExistingSave(void)
{
    if (SAV2_g_hExistSaveOnDisk)
    {
        return FIL_fn_ulGetNumberOfFiles((FIL_tdstFileNameList*)SAV2_g_hExistSaveOnDisk);
    }
    return 0;
}

int SAV2_LastError(void)
{
    return !SAV2_ExitCode;
}
