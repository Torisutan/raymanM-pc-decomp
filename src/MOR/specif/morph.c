#include "CPA_std.h"
#include "HIE/HieSpObj.h"
#include "PO/POStruc.h"
#include "MOR/Specif/morph.h"
#include "GAM/ObjsTbls.h"
#include "GAM/ChanList.h"
#include "GAM/STRUCTUR/Objects.h"
#include "GLI/VisuS_st.h"
#include "MOR/MOR.h"
#include "GAM/Actions/3dData.h"

extern MOR_tdstMorphStruct g_MorphTasksList[50];

/* 0x0053AD00 */
PO_tdstPhysicalObject* MOR_fn_hGetMorphedObject(short _xIndex)
{
    return g_MorphTasksList[(int)_xIndex].pMorphedPhysicalObject;
}
