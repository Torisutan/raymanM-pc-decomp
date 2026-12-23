#include "CPA_std.h"
#include "gam/actions/3ddata.h"

extern unsigned char g_ucDebugCamera;

void GAM_fn_vCheckIfDebugCamera(HIE_tdstSuperObject** hCamera)
{
    if (g_ucDebugCamera != 0)
        *hCamera = g_stEngineStructure.h_StdCamCaracter;
}
