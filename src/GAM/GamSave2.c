#include "CPA_std.h"
#include "AI/GSParam.h"
#include "FIL/FIL_Pub.h"
#include "GAM/GamSave2.h"
#include "MMG/CpaMmg.h"

extern struct SAV2_tdstElement_* SAV2_fn_p_stFindElementByNameExpanded(char* p_szElementName);
extern void SAV2_fn_vFreeAnElement(struct SAV2_tdstElement_* p_stElement);
extern void SAV2_fn_vSetAValueAtIndex(char* p_szElementName, unsigned int ulElementNumber, void* p_stParam);
extern void SAV2_fn_xGetAValueAtIndex(char* p_szElementName, unsigned int ulElementNumber, void* p_stParam);
extern int SAV2_g_hExistSaveOnDisk;
extern unsigned char SAV2_ExitCode;

unsigned char SAV2_fn_bIsExist(char* p_szElementName)
{
    return (SAV2_fn_p_stFindElementByNameExpanded(p_szElementName) != NULL) ? 1 : 0;
}

void SAV2_fn_vDeleteAField(char* p_szElementName)
{
    struct SAV2_tdstElement_* p_stElement;
    p_stElement = SAV2_fn_p_stFindElementByNameExpanded(p_szElementName);
    if (p_stElement != NULL)
        SAV2_fn_vFreeAnElement(p_stElement);
}

void SAV2_fn_vDeletePipelineElement(char* p_szElementName)
{
    SAV2_tdstElement* p_stElement;
    p_stElement = SAV2_fn_p_stFindElementByNameExpanded(p_szElementName);
    if ((p_stElement != NULL) && ((p_stElement->ucDataInformation & 0x10) == 0))
        SAV2_fn_vFreeAnElement(p_stElement);
}

void SAV2_fn_vSetASingleValue(char* p_szElementName, void* p_stParam)
{
    SAV2_fn_vSetAValueAtIndex(p_szElementName, 0, p_stParam);
}

void SAV2_fn_xGetASingleValue(char* p_szElementName, void* p_stParam)
{
    SAV2_fn_xGetAValueAtIndex(p_szElementName, 0, p_stParam);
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
