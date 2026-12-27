#include "ERM/CpaError.h"
#include "GLI/Memory.h"

#ifdef WIN32
#include <direct.h>
#include <io.h>
#endif
#include <fcntl.h>
#include <limits.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>

#include "FIL/FIL_Pub.h"

#include "FIL/Specif/PC_Directory.h"

#define FIL_g_szSearchPathPrefix ("")

void __cdecl FIL_PC_fn_vAddMatchToFileNameList(FIL_tdxHandleToFileNameList hFileNameList,
                                                char *szBase,
                                                struct _finddata_t *p_stFindData,
                                                unsigned long ulAttribMask)
{
    FIL_tdxHandleToFileNameListElement p_stElem;

    if ((p_stFindData->attrib & ulAttribMask) && strcmp(p_stFindData->name, ".") && strcmp(p_stFindData->name, ".."))
    {
        p_stElem = (FIL_tdxHandleToFileNameListElement)HMU_fn_p_vMalloc(sizeof(struct FIL_tdstFileNameListElement_), 1);
        LST2_M_DynamicInitElement(p_stElem);
        if (*szBase != '\0')
        {
            p_stElem->szFileName = (char *)HMU_fn_p_vMalloc(strlen(szBase) + strlen(p_stFindData->name) + 2, 1);
            sprintf(p_stElem->szFileName, "%s\\%s", szBase, p_stFindData->name);
        }
        else
        {
            p_stElem->szFileName = (char *)HMU_fn_p_vMalloc(strlen(p_stFindData->name) + 1, 1);
            sprintf(p_stElem->szFileName, "%s", p_stFindData->name);
        }
        LST2_M_DynamicAddTail(&hFileNameList->hFileNameListAnchor, p_stElem);
    }
}

/* 0x0044D6B0 */
void __cdecl FIL_PC_fn_vSearchOneDirectory(FIL_tdxHandleToFileNameList hFileNameList,
                                            char *szPattern,
                                            unsigned long ulAttrib)
{
    long           _FindHandle;
    struct _finddata_t finddata;

    _FindHandle = _findfirst(szPattern, &finddata);
    if (_FindHandle != -1) {
        FIL_PC_fn_vAddMatchToFileNameList(hFileNameList, FIL_g_szSearchPathPrefix,
                                    &finddata, ulAttrib);
        while (_findnext(_FindHandle, &finddata) != -1) {
            FIL_PC_fn_vAddMatchToFileNameList(hFileNameList, FIL_g_szSearchPathPrefix,
                                        &finddata, ulAttrib);
        }
        _findclose(_FindHandle);
    }
}

void FUN_0044D740(FIL_tdxHandleToFileNameList hFileNameList, char *szDirectory, char *szPattern, unsigned long ulAttrib)
{
    struct _finddata_t finddata;
    char szSearch[260];
    char szSubDirectory[260];
    long hFind;

    strcpy(szSearch, szPattern);
    if (*szDirectory && strrchr(szSearch, '\\'))
    {
        strrchr(szSearch, '\\')[1] = 0;
        strcat(szSearch, szDirectory);
        strcat(szSearch, "\\*.*");
    }
    else
    {
        *strrchr(szSearch, '\\') = 0;
        strcat(szSearch, "\\*.*");
    }
    hFind = _findfirst(szSearch, &finddata);
    if (hFind != -1)
    {
        if ((finddata.attrib & _A_SUBDIR) && strcmp(finddata.name, ".") && strcmp(finddata.name, ".."))
        {
            if (*szDirectory)
                sprintf(szSubDirectory, "%s\\%s", szDirectory, finddata.name);
            else
                sprintf(szSubDirectory, "%s", finddata.name);
            FUN_0044D740(hFileNameList, szSubDirectory, szPattern, ulAttrib);
        }
        while (_findnext(hFind, &finddata) != -1)
        {
            if ((finddata.attrib & _A_SUBDIR) && strcmp(finddata.name, ".") && strcmp(finddata.name, ".."))
            {
                if (*szDirectory)
                    sprintf(szSubDirectory, "%s\\%s", szDirectory, finddata.name);
                else
                    sprintf(szSubDirectory, "%s", finddata.name);
                FUN_0044D740(hFileNameList, szSubDirectory, szPattern, ulAttrib);
            }
        }
        _findclose(hFind);
    }
    strcpy(szSearch, szPattern);
    if (*szDirectory && strrchr(szSearch, '\\'))
    {
        strrchr(szSearch, '\\')[1] = 0;
        strcat(szSearch, szDirectory);
        strcat(szSearch, strrchr(szPattern, '\\'));
    }
    hFind = _findfirst(szSearch, &finddata);
    if (hFind != -1)
    {
        FIL_PC_fn_vAddMatchToFileNameList(hFileNameList, szDirectory, &finddata, ulAttrib);
        while (_findnext(hFind, &finddata) != -1)
            FIL_PC_fn_vAddMatchToFileNameList(hFileNameList, szDirectory, &finddata, ulAttrib);
        _findclose(hFind);
    }
}

unsigned long FIL_fn_ulGetNumberOfFiles(FIL_tdstFileNameList *hFileNameList)
{
    return hFileNameList->hFileNameListAnchor.lNumberOfElementsDyn;
}
