#include "HIE/HIE_types.h"
#include "POS/POS_types.h"
#include <string.h>
#include "MMG/MMG_alloc.h"
#include "GEO/GeoMem.h"
#include "HIE/HIE_globals.h"
#include "GLI/GLI_globals.h"
#include "GLD/GLD_Pub.h"
#include "SPO/HieMtStk.h"
#include "GLI/Vpt3D.h"

#define HIE_g_a_hMatrixStack (HIE_g_a_hMatrixStack_backing + 1)

/* 0x00408E40 */
void HIE_fn_vInitMatrixStack(void)
{
	HIE_g_lNbMatrixInStack=0;
	POS_fn_vSetIdentityMatrix(HIE_g_a_hMatrixStack[HIE_g_lNbMatrixInStack]);
	HIE_g_lNbMatrixInStack++;
	HIE_M_vUpdateStack();
}

/* 0x00408E80 */
ACP_tdxBool HIE_fn_bLoadIdentity(void)
{
	if( HIE_g_lNbMatrixInStack == HIE_C_lMaxMatrixInStack )
		return 0;

	HIE_g_a_hMatrixStack[HIE_g_lNbMatrixInStack] = HIE_g_a_hMatrixStack[0];
	HIE_g_lNbMatrixInStack++;
	HIE_M_vUpdateStack();
	return 1;
}

/* 0x00408EC0 */
ACP_tdxBool HIE_fn_bPopMatrix(void)
{
	if( HIE_g_lNbMatrixInStack == 0 )
		return 0;

	HIE_g_lNbMatrixInStack--;
	HIE_M_vUpdateStack();
	return 1;
}

/* 0x00408EF0 */
ACP_tdxBool HIE_fn_bStoreMatrix( void *_hMatrix )
{
	if( HIE_g_lNbMatrixInStack == HIE_C_lMaxMatrixInStack )
		return 0;

	HIE_g_a_hMatrixStack[HIE_g_lNbMatrixInStack] = _hMatrix;

	HIE_g_lNbMatrixInStack++;
	HIE_M_vUpdateStack();
	return 1;
}

/* 0x00408E20 */
void HIE_fn_vCreateMatrixStack(void)
{
    HIE_g_a_hMatrixStack[0] = GEO_fn_hCreateMatrix();
    HIE_g_lNbMatrixInStack  = 1;
}
