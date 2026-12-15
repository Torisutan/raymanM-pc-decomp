#include <stdio.h>
#include <string.h>
#include <malloc.h>
#include "GAM/GameEng.h"
#include "AI/AI_globals.h"
#include "MMG/SNA_reloc.h"
#include "MMG/MMG_globals.h"
#include "AI/AI_types.h"
#include "GAM/GAM_globals.h"
#include "GAM/GamOpt.h"
#include "GAM/GAM_PC_session.h"
#include "MGT/MGT_globals.h"
#include "GAM/GAM_types.h"
#include "GAM/Actions/StdGame.h"
#include "GAM/TextFrmt.h"
#include "GMT/GMT_types.h"
#include "ERM/CpaError.h"
#include "GAM/ErrGame.h"
#include "GAM/GAM_pc.h"
#include "HIE/HIE_types.h"
#include "POS/POS_types.h"
#include "GAM/PlayAnim.h"
#include "SAI/SAI.h"
#include "GLI/Init_Gli.h"
#include "SHW/ShwFunct.h"
#include "GLI/watrplan.h"
#include "GLI/light.h"
#include "GLI/Camera.h"
#include "FON/fonfont.h"
#include "GAM/Always.h"
#include "GAM/ZeMem.h"
#include "SND/sndtype.h"
#include "SND/sndfile.h"
#include "GAM/PlayAnim/Interpol/a3x_mem.h"
#include "GLD/GLD_Pub.h"
#include "GLI/Vpt3D.h"
#include "GAM/Family.h"
#include "GAM/ObjType.h"
#include "GAM/STRUCTUR/Engmode.h"
#include "COL/COL_types.h"
#include "FIL/File.h"
#include "GLI/misc_trivial.h"
#include "GLI/CdFileLoader.h"
#include "GLI/ui_state.h"
#include "GLI/Init_Gli_helpers.h"
#include "SND/SND.h"
#include "AGO/AGO_pub.h"
#include "GEO/GeoMem.h"
#include "TMP/Tmp_Ext.h"
#include "GAM/Actions/Dynam.h"
#include "MOR/MOR.h"
#include "GAM/ZdxStuff.h"
#include "GAM/Actions/MS_Micro.h"
#include "MGT/MGTProto.h"
#include "GLI/Object.h"
#include "AI/AI_Proto.h"
#include "GAM/GamSave.h"
#include "IPT/IPT_Str.h"
#include "IPT/IPT.h"
#include "FON/FonPub.h"
#include "SND/sound3D.h"
#include "SND/sndldbin.h"
#include "GLI/GLI_Defn.h"
#include "GAM/STRUCTUR/Engmode.h"
#include "GAM/Micros.h"
#include "IPT/IPT_globals.h"
#include "GAM/Basic.h"
#include "IPT/IPT_Main.h"

/* 0x0042BF30 */
void fn_vReinitTheStaticHierarchie(HIE_tdstSuperObject *hSuperObject)
{
    HIE_tdstSuperObject *hChild;

    HIE_fn_vSetSuperObjectDrawMask(hSuperObject, HIE_fn_lGetSuperObjectDrawMask(hSuperObject) | ~GLI_C_lHasNoMirror);
    for (hChild = hSuperObject->hFirstElementDyn; hChild != NULL; hChild = hChild->hNextBrotherDyn)
    {
        fn_vReinitTheStaticHierarchie(hChild);
    }
}

void fn_vInitGameLoop(void)
{
    unsigned char ucEngineMode;

    ucEngineMode = g_stEngineStructure.eEngineMode;

    GAM_fn_vSetEngineInLevelMode();

    fn_vReinitEngineClock();
    HIE_fn_vInitGlobalMatrixFrameCounter(0);

    if (fn_bIsNextLevelNameValid())
    {
        fn_vSetLevelName(fn_p_szGetNextLevelName());
        fn_vFreeNextLevelName();
    }
    else
    {
        fn_vSetLevelName(fn_p_szGetFirstLevelName());
    }

    fn_vInitAllObjectsWhenNewGameStart();
    SAI_fn_bInitAllWhen(1);

    fn_vChangeEngineMode(5);

    fn_vInitLevelLoop();
    fn_vChangeEngineMode(ucEngineMode);

    fn_vTestUnusedComport();
    TFMT_vInitTextAfficheStructure();
    GAM_MultiVP_fn_vInitMultiPlayerMode();
}
