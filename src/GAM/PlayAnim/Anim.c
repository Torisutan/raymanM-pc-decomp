#include "GAM.h"
#include "GAM/PlayAnim.h"
#include "GAM/Actions/3dData.h"
#include "GAM/STRUCTUR/State.h"
#include "GAM/PlayAnim/Anim.h"

#include "GAM/PlayAnim/PlayAnim.h"
#include "FON/fonfont.h"

extern FON_tdstGeneral FON_g_stGeneral;

/* 0x00449F00 */
char* FON_fn_szGetTextPointerForHandle(int hString)
{
    char** pstText; int iIndex; if (hString == -1) return NULL; if (hString < 20000) return ((char**)FON_g_stGeneral.d_sLanguageArray[g_stEngineStructure.ucCurrentLanguage].d_pTextsArray)[hString]; pstText = (char**)FON_g_stGeneral.p_stCommonLanguage->d_pTextsArray; pstText = (char**)(pstText - 20000); return *(char**)((char*)pstText + (iIndex = hString * 4));
}

/* 0x005414E0 */
void __cdecl ANI_fn_vFreeze(HIE_tdxHandleToSuperObject hSuperObjPerso)
{
    MS_tdxHandleTo3dData h_Current3dData = M_GetMSHandle(hSuperObjPerso, 3dData);

    if (fn_uc3dDataGetFrameRate(h_Current3dData))
        fn_v3dDataSetFrameRate(h_Current3dData, 0);
}

/* 0x00541500 */
void __cdecl ANI_fn_vUnFreeze(HIE_tdxHandleToSuperObject hSuperObjPerso)
{
    MS_tdxHandleTo3dData h_Current3dData = M_GetMSHandle(hSuperObjPerso, 3dData);

    if (!fn_uc3dDataGetFrameRate(h_Current3dData))
    {

        fn_v3dDataSetFrameRate(h_Current3dData, fn_scGetSpeedInState(fn_h3dDataGetCurrentState(h_Current3dData)));

        PLA_fn_vSetCurrFrame(hSuperObjPerso, (short)(fn_uw3dDataGetCurrentFrame(h_Current3dData) + 1));
    }
}
