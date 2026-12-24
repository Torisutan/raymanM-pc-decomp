#include <string.h>
#include "HMU.h"

void *FUN_00468070(void *pv_Dest, const void *pv_Src, unsigned int uiSize)
{
    return memcpy(pv_Dest, pv_Src, uiSize);
}

void *usnd_memset(void *pv_Dest, int iValue, unsigned int uiSize)
{
    return memset(pv_Dest, (unsigned char)iValue, uiSize);
}

void *usnd_malloc(unsigned int uiSize)
{
    return HMU_fn_pvSndMalloc(uiSize);
}

void usnd_free(void *pvPtr)
{
    HMU_fn_vSndFree(&pvPtr);
}
