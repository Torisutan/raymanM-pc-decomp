#include <math.h>
#include <stddef.h>
#include "IPT/IPT.h"
#include "IPT/IPT_KDef.h"
#include "INO/INO.h"

/* 0x00405F70 */
unsigned char __cdecl IPT_fn_bIsKeyWordValid_Sequence(IPT_tdstKeyWordElement *_hKeyWordElement)
{
    unsigned char ucReturn = IPT_C_TRUE;
    unsigned long i;

    IPT_g_ulSequenceAnalyseNumber = 0;
    IPT_g_hNextParameter = _hKeyWordElement + 2;
    for (i = 0; ucReturn && i < _hKeyWordElement[1].u_ElementUnion.ulNumberOfSequence; i++)
        ucReturn = (unsigned char)(ucReturn &
                   ((IPT_fn_bIsKeyWordValid(IPT_g_hNextParameter) == IPT_C_TRUE) ? IPT_C_TRUE : IPT_C_FALSE));

    return (ucReturn);
}
