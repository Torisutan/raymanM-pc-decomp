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

/* 0x00408E20 */
void HIE_fn_vCreateMatrixStack(void)
{
    HIE_g_a_hMatrixStack[0] = GEO_fn_hCreateMatrix();
    HIE_g_lNbMatrixInStack  = 1;
}
