#ifndef GLI_MATERIAL_ST_H
#define GLI_MATERIAL_ST_H

#include "MTH/MTH3D.h"
#include "GEO.h"
#include "acp_base.h"
#include "HDL/HDL.h"
#include "MTH/MTH2D.h"
#include "HDL/GmtHandl.h"
#include "MEC/hMecMatC.h"
#include "GMT/GmtProto.h"
#include "GMT/GmtStruc.h"
#include "GMT/GmtFunct.h"
#include "POS.h"
#include "PRT/PrtSrc.h"
#include "PRT/PrtSyst.h"
#include "PRT/PointPrt.h"
#include "PRT/SegmtPrt.h"
#include "PRT/SprtPrt.h"
#include "GLI.h"
#include "GLI/Specif/PC_Material.h"

typedef struct GLI_tdstMultiMaterial_
{
    struct GLI_tdstTexture_ *pst_Texture;
    unsigned char c_Operator;
    unsigned char c_ColorOperator;
    unsigned char c_UVSource;
    unsigned char c_Flags;
    unsigned long ulTextureProperties;
    MTH_tdxReal a2_fStaticTrans[2];
    MTH_tdxReal a2_fSpeedTrans[2];
    MTH_tdxReal a2_fSpeedRot[2];
    MTH_tdxReal a2_fSpeedRot2[2];
    MTH_tdxReal a2_fDynamicTrans[2];
    MTH_tdxReal a2_fDynamicRot[2];
    MTH_tdxReal fScaleU;
    MTH_tdxReal fScaleV;
    unsigned long ulSetMaterialFunction;
} GLI_tdstMultiMaterial;

struct GLI_tdstMaterial_
{
    unsigned long ulMaterialType;
    GEO_tdstColor stAmbient;
    GEO_tdstColor stDiffuse;
    GEO_tdstColor stSpecular;
    GEO_tdstColor stColor;
    unsigned long dwActualRefreshNumber;
    GLI_tdstAnimatedTextureNode *p_stFistAnimatedTExtureNode;
    GLI_tdstAnimatedTextureNode *p_stActualAnimatedTExtureNode;
    unsigned short uwNumberOfDisplayNode;
    MTH_tdxReal xActualDisplayTimeSinceStartOfLastTexture;
    unsigned short uwUnknown_58;
    unsigned short uwFlags;
    unsigned long ulCoefChangeCounter;
    unsigned long ulMultiTextureType;
    unsigned long ulNbTextureStages;
    GLI_tdstMultiMaterial a_stMultiMaterial[4];
};

#endif
