#include <stddef.h>
#include <string.h>
#include "GAM/GameEng.h"
#include <malloc.h>
#include <math.h>
#include <stdlib.h>
#include "ACP/ACP_types.h"
#include "GAM/GAM_types.h"
#include "DNM/DNM_types.h"
#include "GAM/PlayAnim.h"
#include "GAM/Actions/CollSet.h"
#include "GAM/Actions/MSSound.h"
#include "MTH/MTH3D.h"
#include "HIE/HIE_types.h"
#include "HIE/HieSpObj.h"
#include "AI/AI_types.h"
#include "IPT/IPT_Main.h"
#include "SCT/SectExt.h"
#include "IPT/IPT_Hdl.h"
#include "AI/EnumType.h"
#include "FON/fontext.h"
#include "GLI/Brightness.h"
#include "AI/AI_globals.h"
#include "MTH/MTH_xNeg.h"
#include "MEC/DNMSurSt.h"
#include "GAM/Actions/StdGame.h"
#include "GAM/TextFrmt.h"
#include <math.h>
#include "GAM/GAM_types.h"
#include "GAM/HitPts.h"
#include "GAM/Caps.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "POS/POS_types.h"
#include "GLI/Camera.h"
#include "GAM/Actions/MSWay.h"
#include "GEO/GEO_types.h"
#include "GAM/PlayAnim.h"
#include "HIE/HIE_types.h"
#include "SPO/HieDef.h"
#include "AI/GSParam.h"
#include "TMR/Specif/counter.h"
#include "AI/StrIntel.h"
#include "HIE/HieSpObj.h"
#include "AI/WPgraphe.h"
#include <string.h>
#include <math.h>
#include "GAM/GAM_types.h"
#include "GMT/GMT_types.h"
#include "MMG/MMG_globals.h"
#include "GAM/GAM_globals.h"
#include "AI/StrIntel.h"
#include "AI/AITools.h"
#include "RND/RND_Main.h"

/* 0x004E1940 */
unsigned short __cdecl fn_xMaskOfObstacle(DNM_tdstObstacle *_p_stObstacle)
{
    if (_p_stObstacle != (void *)0)
    {
        GMT_tdxHandleToGameMaterial hGameMaterial = DNM_M_hObstacleGetCollidedMaterial(_p_stObstacle);
        if (GMT_fn_b_ulIsValid(hGameMaterial))
        {
            GMT_tdxHandleToCollideMaterial hMaterialCollide = GMT_fn_hGetCollideMaterial(hGameMaterial);
            if (hMaterialCollide != 0 && hMaterialCollide != (GMT_tdxHandleToCollideMaterial)-1)
                return GMT_fn_hGetCollideMaterialIdentifier(hMaterialCollide);
        }
    }
    return 0;
}

/* 0x004E72F0 */
tdstNodeInterpret *__cdecl fn_p_stEvalRed(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue)
{
    long lValue;

    p_stTree = fn_p_stEvalRedOrGreenOrBlueOrAlpha(p_SuperObjPerso, p_stTree, &lValue);
    M_GetSetParam_RedValue(p_stValue)=lValue;
    return p_stTree;
}

/* 0x004E7380 */
tdstNodeInterpret *__cdecl fn_p_stEvalGreen(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue)
{
    long lValue;

    p_stTree = fn_p_stEvalRedOrGreenOrBlueOrAlpha(p_SuperObjPerso, p_stTree, &lValue);
    M_GetSetParam_GreenValue(p_stValue)=lValue;
    return p_stTree;
}

/* 0x004E73B0 */
tdstNodeInterpret *__cdecl fn_p_stEvalBlue(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue)
{
    long lValue;

    p_stTree = fn_p_stEvalRedOrGreenOrBlueOrAlpha(p_SuperObjPerso, p_stTree, &lValue);
    M_GetSetParam_BlueValue(p_stValue)=lValue;
    return p_stTree;
}

/* 0x004E73E0 */
tdstNodeInterpret *__cdecl fn_p_stEvalRGBA(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, AI_tdstGetSetParam *p_stValue)
{
    p_stTree = fn_p_stEvalRGB(p_SuperObjPerso, p_stTree, p_stValue);
    p_stTree = fn_p_stEvalAlpha(p_SuperObjPerso, p_stTree, p_stValue);
    return p_stTree;
}

/* 0x004E7440 */
long __cdecl fn_lAddColor(long color1, long color2)
{
    RGBAStruct c1;
    RGBAStruct c2;
    RGBAStruct c3;
    long r, g, b, a;

    RGBA_Color(c1) = color1;
    RGBA_Color(c2) = color2;

    r = RGBA_Red(c1)   + RGBA_Red(c2);
    g = RGBA_Green(c1) + RGBA_Blue(c2);
    b = RGBA_Blue(c1)  + RGBA_Green(c2);
    a = RGBA_Alpha(c1) + RGBA_Alpha(c2);

    if (r < 0) r = 0; else if (r > 100) r = 100;
    if (g < 0) g = 0; else if (g > 100) g = 100;
    if (b < 0) b = 0; else if (b > 100) b = 100;
    if (a < 0) a = 0; else if (a > 100) a = 100;

    RGBA_Red(c3)   = r;
    RGBA_Green(c3) = g;
    RGBA_Blue(c3)  = b;
    RGBA_Alpha(c3) = a;

    return (RGBA_Color(c3));
}
