#include <stddef.h>
#include "SAI/SAI.h"

/* 0x0053BC40 */
unsigned char __cdecl SAI_fn_bInsertBoolInTable(void *_p_vValue, unsigned char ucMask, SAI_tdeFlags _eFlags)
{
    return SAI_fn_bInsertAnElementInList(SAI_g_p_stInternalStructure, _p_vValue, (unsigned long)ucMask, SAI_eType1, _eFlags);
}

/* 0x0053BC70 */
unsigned char __cdecl SAI_fn_bInsertCharInTable(void *_p_vValue, SAI_tdeFlags _eFlags)
{
    return SAI_fn_bInsertAnElementInList(SAI_g_p_stInternalStructure, _p_vValue, 1, SAI_eType8, _eFlags);
}

/* 0x0053BC90 */
unsigned char __cdecl SAI_fn_bInsertLongInTable(void *_p_vValue, SAI_tdeFlags _eFlags)
{
    return SAI_fn_bInsertAnElementInList(SAI_g_p_stInternalStructure, _p_vValue, 4, SAI_eType32, _eFlags);
}

/* 0x0053BCB0 */
unsigned char __cdecl SAI_fn_bInsertPointerInTable(void *_p_vValue, SAI_tdeFlags _eFlags)
{
    return SAI_fn_bInsertAnElementInList(SAI_g_p_stInternalStructure, _p_vValue, 8, SAI_eTypePointer, _eFlags);
}

/* 0x0053BD00 */
unsigned char __cdecl SAI_fn_bRemoveValueFromTable(void *_p_vValue, SAI_tdeFlags _eFlags)
{
    return SAI_fn_bFreeAnElementFromList(SAI_g_p_stInternalStructure, _p_vValue, _eFlags);
}

/* 0x0053BDA0 */
unsigned char __cdecl SAI_fn_bInsertArrayInTable(void *_p_vValue, unsigned long _ulSize, SAI_tdeFlags _eFlags)
{
    return SAI_fn_bInsertAnElementInList(SAI_g_p_stInternalStructure, _p_vValue, _ulSize, SAI_eTypeXX, _eFlags);
}

/* 0x0053BCD0 */
unsigned char __cdecl SAI_fn_bInsertFloatInTable(void *_p_vValue, SAI_tdeFlags _eFlags)
{
    return SAI_fn_bInsertLongInTable(_p_vValue, _eFlags);
}

/* 0x0053BCE0 */
unsigned char __cdecl SAI_fn_bInsertMTHVectorInTable(void *_p_vValue, SAI_tdeFlags _eFlags)
{
    return SAI_fn_bInsertArrayInTable(_p_vValue, 3 * 4, _eFlags);
}
