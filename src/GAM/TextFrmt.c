#include "GAM/GAM_types.h"
#include "GAM/TextFrmt.h"
#include <string.h>
#include <stdlib.h>
#include "GAM/GAM_globals.h"
#include "POS/POS_types.h"
#include "RND/RND.h"
#include "GAM/ObjsTbls.h"
#include "GAM/Family.h"
#include "GAM/PlayAnim.h"
#include "SPO/HieDef.h"
#include "MTH/MTH_xNeg.h"

/* 0x0043C8E0 */
void __cdecl TFMT_vInitTextAfficheStructure(void)
{
    register int iCpt = 0;
    register int iSizeOfStructure = sizeof(tdstInfoTextAffiche);

    for (; iCpt < MAX_TEXTAFFICHE; iCpt++)
    {
        memset( &g_stInfoTextAffiche[iCpt], 0x00, iSizeOfStructure );
        g_stInfoTextAffiche[iCpt].bFirstInit = 1;
        g_bFreeTextAfficheBlocs[iCpt] = 1;
        gp_SuperObjPersoGenerated[iCpt] = NULL;
    }
}

/* 0x0043C9A0 */
void __cdecl TFMT_ucClearNumberOfCurrentTextAffiche(HIE_tdstSuperObject *p_SuperObjPersoTreated)
{
    unsigned char i;

    for (i = 0; i < MAX_TEXTAFFICHE; i++)
    {
        if (p_SuperObjPersoTreated == gp_SuperObjPersoGenerated[i])
        {
            g_bFreeTextAfficheBlocs[i] = 1  ;
            gp_SuperObjPersoGenerated[i] = NULL;
            memset( &g_stInfoTextAffiche[i], 0x00, sizeof(tdstInfoTextAffiche) );
            g_stInfoTextAffiche[i].bFirstInit = 1  ;
            break;
        }
    }
}

MTH_tdxReal TFMT_ga_fLetterSpacing[TFMT_MAX_WIDTHTABLEELMENT] ;

/* 0x0043CA10 */
void __cdecl TFMT_vInitScapingTable(MTH_tdxReal _xValue)
{
    long i;

    for (i = 0; i < TFMT_MAX_WIDTHTABLEELMENT; i++)
        TFMT_ga_fLetterSpacing[i] = _xValue;
}
