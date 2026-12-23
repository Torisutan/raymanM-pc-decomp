#include "SND/SND.h"
#include "GLI/light.h"
#include "SPO.h"
#include "HIE/HieSpObj.h"
#include "GLI.h"
#include "GLI/send.h"
#include "GLI/watrplan.h"
#include "GLI/GLD.h"
#include "GLI/Camera.h"
#include "GLI/Object.h"
#include "POS.h"
#include "AGO/AGO.h"
#include "SPO/HieMtStk.h"
#include "SPO/HieExt.h"
#include "GLD/GLD_Pub.h"
#include "SPO/HieDraw.h"
#include "GEO.h"
#include "SCT/Sector.h"
#include "SCT/Specif/PC_Sectmir.h"
#include "SCT/SectExt.h"
#include "MTH/MTH3D.h"
#include "GEO/GeoObj.h"
#include "GEO/Culling.h"

int fn_iZCompare(void* arg1, void* arg2)
{
    float x;
    x = ((MTH3D_tdstVector*)arg2)->xZ -
        ((MTH3D_tdstVector*)arg1)->xZ;
    return x;
}
