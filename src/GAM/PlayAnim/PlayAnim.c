#include "GAM/PlayAnim.h"
#include "POS/POS_types.h"
#include "MTH/MTH3D.h"
#include "MTH/MTH_flt.h"
#include "GAM/Actions/3dData.h"
#include "TMP/Tmp_Ext.h"
#include "GEO/GeoMem.h"
#include "GEO/GEO_types.h"
#include "HIE/HIE_types.h"
#include "HIE/HieSpObj.h"
#include "GAM/GAM_globals.h"
#include "MOR/MOR.h"
#include "GAM/ZdxStuff.h"
#include "GAM/PlayAnim/PlayEvts.h"
#include "GAM/ia_dnm.h"
#include "GAM/PlayAnim/Interpol/a3x_cach.h"
#include "GAM/PlayAnim/PlayAnim.h"
#include "GAM/Actions/StdGame.h"
#include "RND/RND_Main.h"
#include "SPO/HieDef.h"
#include "GAM/Family.h"
#include "GAM/PlayAnim/Interpol/a3x_intn.h"

/* 0x00434A50 */
void __cdecl PLA_fn_vRefreshGlobalMatrixOfAnimsHierarchy(HIE_tdstSuperObject *_hSprObj)
{
    register long lType;
    HIE_tdstSuperObject *hChild;

    lType = _hSprObj->ulTypeOfLinkedObject;

    if (lType & (HIE_C_ulSuperObject | HIE_C_ulPO | HIE_C_ulPO_Mirror))
    {
        POS_fn_vMulMatrixMatrix(HIE_fn_hGetSuperObjectGlobalMatrix(_hSprObj), HIE_fn_hGetSuperObjectGlobalMatrix(HIE_fn_hGetSuperObjectFather(_hSprObj)), HIE_fn_hGetSuperObjectMatrix(_hSprObj));
    }
    else return;

    for (hChild = _hSprObj->hFirstElementDyn; hChild != NULL; hChild = hChild->hNextBrotherDyn)
        PLA_fn_vRefreshGlobalMatrixOfAnimsHierarchy(hChild);
}

/* 0x004354D0 */
BOOL PLA_fn_bTestIfEndOfAction(HIE_tdstSuperObject *hSuperObj)
{
	MS_tdxHandleTo3dData h_Current3dData = M_GetMSHandle(hSuperObj,3dData);

	if(    fn_uc3dDataGetFlagEndState(h_Current3dData)
		&& fn_h3dDataGetCurrentState(h_Current3dData)==fn_h3dDataGetWantedState(h_Current3dData) )
	{
		return(TRUE);
	}
	return(FALSE);
}

static HIE_tdxHandleToSuperObject PLA_g_d_stSupObjHeap;

/* 0x00434100 */
void __cdecl PLA_fn_vCreateSupObjHeap(void)
{

    PLA_g_d_stSupObjHeap = HIE_fn_p_stCreateSuperObjectTab(__PLA_NB_MAX_SUPOBJ__ + 1);
    g_Randomhandle = 0;
}

/* 0x00435290 */
MTH3D_tdstMatrix *__cdecl PLA_fn_stGetAngularSpeedMatrix(HIE_tdstSuperObject *p_stSuperObject, short sLastFrame)
{
    MS_tdxHandleTo3dData h_Current3dData;
    struct tdstState_ *p_stCurrentState;
    tdstAnim3d *p_stCurrentAnim;
    static MTH3D_tdstMatrix stSpeedMatrix;
    int i;
    ACP_tdxBool bSpeedMatrix = FALSE;

    h_Current3dData = M_GetMSHandle(p_stSuperObject, 3dData);
    p_stCurrentState = fn_h3dDataGetCurrentState(h_Current3dData);
    p_stCurrentAnim = p_stCurrentState->p_stAnim;

    if (p_stCurrentAnim != NULL)
    {
        MTH3D_tdstMatrix stMatrix;

        MTH3D_M_vSetIdentityMatrix(&stSpeedMatrix);
        for (i = sLastFrame + 1; i <= fn_uw3dDataGetCurrentFrame(h_Current3dData); i++)
        {
            if (fn_p_stGetAngularSpeedMatrix(p_stCurrentAnim, (unsigned short)i, &stMatrix))
            {
                MTH3D_M_vMulMatrixMatrix(&stSpeedMatrix, &stSpeedMatrix, &stMatrix);
                bSpeedMatrix = TRUE;
            }
        }
    }
    return bSpeedMatrix ? &stSpeedMatrix : NULL;
}
